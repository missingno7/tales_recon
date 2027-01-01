"""Token-level spelling bridge for recovery/names.json; proofs use mechanical text.

Exclusions are identities detected in the unrenamed source, not a second name
registry. They must stay fixed after a rename (including in a fresh process).
"""
from functools import lru_cache
import io
import json
from pathlib import Path
import re

ROOT = Path(__file__).resolve().parents[1]
SOURCE_SUFFIXES = frozenset(('.c', '.h', '.asm'))
IDENTIFIER = re.compile(r'[A-Za-z_][A-Za-z0-9_]*\Z')
C_KEYWORDS = frozenset(('auto break case char const continue default do double else enum extern float '
    'for goto if int long register return short signed sizeof static struct switch typedef union '
    'unsigned void volatile while inline restrict _Alignas _Alignof _Atomic _Bool _Complex '
    '_Generic _Imaginary _Noreturn _Static_assert _Thread_local alignas alignof bool constexpr '
    'false nullptr static_assert thread_local true typeof typeof_unqual _BitInt').split())
# Pre-existing tokens (including comments), measured before enabling renames.
EXCLUDED = frozenset(('resident_F_8690', 'resident_F_86C0', 'resident_F_86E0', 'resident_F_86EE'))
# Comments precede literals so apostrophes/quotes in prose do not hide tokens.
TOKENS = re.compile(r"""/\*.*?\*/|//[^\n]*|"(?:\\.|[^"\\])*"|'(?:\\.|[^'\\])*'|(?<![A-Za-z0-9_])[A-Za-z_][A-Za-z0-9_]*""", re.S)
WORDS = re.compile(r'(?<![A-Za-z0-9_])[A-Za-z_][A-Za-z0-9_]*(?![A-Za-z0-9_])')


def mechanical(key):
    if key.startswith('G_'):
        if not re.fullmatch(r'G_h[0-9]{2}_[0-9A-F]{4}', key):
            raise ValueError('invalid global identity: ' + key)
        return key
    match = re.fullmatch(r'(resident|ov([0-9]{2}))_F_([0-9A-F]{4})', key)
    if not match:
        raise ValueError('invalid function identity: ' + key)
    return 'F_h%s_%s' % (match[2] or '00', match[3])


@lru_cache(maxsize=None)
def load_registry(root=None):
    path = Path(root or ROOT) / 'recovery/names.json'
    if not path.exists():
        return {}
    document = json.loads(path.read_bytes())
    if document.get('schema_version') != 1:
        raise ValueError('unsupported names.json schema')
    entries = {}
    seen = {}
    for kind in ('functions', 'globals'):
        for key, row in document[kind].items():
            symbol, name = mechanical(key), row['name']
            if not IDENTIFIER.fullmatch(name) or name in C_KEYWORDS:
                raise ValueError('invalid readable name for %s: %s' % (key, name))
            for token in (symbol, '_' + symbol, name, '_' + name):
                if token in seen and seen[token] != key:
                    raise ValueError('name collision: %s (%s, %s)' % (token, seen[token], key))
                seen[token] = key
            entries[key] = name
    # Also reject a readable name that steals an unmapped mechanical identity.
    for key, name in entries.items():
        if re.fullmatch(r'_?[FG]_h[0-9]{2}_[0-9A-F]{4}', name):
            raise ValueError('readable name is mechanical: ' + key)
    return entries


@lru_cache(maxsize=None)
def _maps(root=None):
    forward = {}
    for key, name in load_registry(root).items():
        if key in EXCLUDED:
            continue
        symbol = mechanical(key)
        forward.update({symbol: name, '_' + symbol: '_' + name})
    return forward, {value: key for key, value in forward.items()}


def translate(text, mapping):
    """Preserve every byte, including line endings and non-ASCII source text."""
    binary = isinstance(text, bytes)
    if binary:
        text = text.decode('latin-1')
    def replace(match):
        token = match[0]
        if token.startswith(('/*', '//')):
            return WORDS.sub(lambda m: mapping.get(m[0], m[0]), token)
        return mapping.get(token, token)
    result = TOKENS.sub(replace, text)
    return result.encode('latin-1') if binary else result


def to_mechanical(text, root=None):
    return translate(text, _maps(root)[1])


def to_readable(text, root=None):
    return translate(text, _maps(root)[0])


def identity(token, root=None):
    """Return a token's mechanical C spelling (including an ABI underscore)."""
    return _maps(root)[1].get(token, token)



def split_source_ref(ref):
    """A source reference is a path, optionally followed by #C_identifier."""
    path, separator, name = str(ref).partition('#')
    if not path or separator and not IDENTIFIER.fullmatch(name):
        raise ValueError('invalid source reference: ' + str(ref))
    return path, name if separator else None


def source_path(root, ref, *, scratch=False, external=False):
    """Validate and resolve the physical file, including module references."""
    from repo_paths import canonical_path, candidate_path
    path, _ = split_source_ref(ref)
    if external:
        # Only explicit candidate handoffs that previously read an arbitrary
        # Path may opt in. Canonical inputs and ordinary scratch stay bounded.
        from common import require
        require(scratch, 'external source requires scratch mode')
        selected = Path(path)
        require(selected.is_absolute(), 'external source requires an absolute candidate path')
        selected = selected.resolve()
        require('to_delete' not in (part.lower() for part in selected.parts),
                'quarantined candidate input is forbidden')
        if not selected.is_relative_to(Path(root).resolve()):return selected
    return candidate_path(root, Path(root) / path) if scratch else canonical_path(root, path)


def source_files(root, ref):
    """The files a module reference reads: the module and the headers it includes, each once."""
    found = [source_path(root, ref)]
    for path in (p for p in found if p.is_file()):
        for header in _INCLUDE.findall(path.read_bytes().decode('latin-1')):
            target = Path(root) / 'src' / header
            if target not in found:found.append(target)
    return found


# Modules are readability groups, not object/TU claims. Masking comments and
# literals keeps braces in prose/strings harmless. Support ANSI and K&R headers.
_C_NONCODE = re.compile(r"""/\*.*?\*/|//[^\n]*|"(?:\\.|[^"\\])*"|'(?:\\.|[^'\\])*'""", re.S)
_C_DEFINITION = re.compile(
    r'^[ \t]*(?:(?:[A-Za-z_]\w*)[ \t]+|\*[ \t]*)*?'
    r'([A-Za-z_]\w*)[ \t]*\([^;{}]*\)[ \t\r\n]*'
    r'(?:[A-Za-z_][^{};]*;[ \t\r\n]*)*\{', re.M)


def module_parts(text):
    """The shared prefix of a module and its functions (``_module_parts``); one parse for each text."""
    shared, parts = _module_parts(text)
    return shared, dict(parts)


@lru_cache(maxsize=64)
def _module_parts(text):
    """Return (shared prefix, {name: commented definition}); refuse ambiguity.

    No preprocessor conditionals or inter-function declarations: everything
    shared must precede the first definition. This is a small source extractor,
    not a C preprocessor. Unsupported shapes fail before exact compilation.
    """
    if re.search(r'^\s*#\s*(?:if|ifdef|ifndef|elif|else|endif)\b', text, re.M):
        raise ValueError('module source conditionals are unsupported')
    blank = lambda m: re.sub(r'[^\r\n]', ' ', m[0])
    masked = re.sub(r'^[ \t]*#(?:[^\\\n]|\\\r?\n|\\.)*', blank, _C_NONCODE.sub(blank, text), flags=re.M)
    headers = {m.end()-1: m for m in _C_DEFINITION.finditer(masked)}
    spans = []; depth = 0; header = None
    for i, char in enumerate(masked):
        if char == '{':
            if depth == 0:
                header = headers.get(i)
                if header and header[1] in C_KEYWORDS:
                    header = None
            depth += 1
        elif char == '}':
            depth -= 1
            if depth < 0:
                raise ValueError('unbalanced module braces')
            if depth == 0 and header:
                start = header.start()
                # Attach immediately preceding comments, never a declaration
                # or a comment separated from the header by a blank line.
                comments = [m for m in _C_NONCODE.finditer(text[:start]) if m[0].startswith(('/*','//'))]
                for comment in reversed(comments):
                    gap = text[comment.end():start]
                    if gap.strip() or gap.count('\n') > 1:
                        break
                    line_start = text.rfind('\n', 0, comment.start()) + 1
                    if text[line_start:comment.start()].strip():
                        break
                    start = line_start
                end = i + 1
                if text[end:end+2] == '\r\n': end += 2
                elif text[end:end+1] == '\n': end += 1
                spans.append((header[1], start, end))
                header = None
    if depth or not spans:
        raise ValueError('unbalanced or missing module definitions')
    parts = {}; cursor = spans[0][1]
    for name, start, end in spans:
        if name in parts:
            raise ValueError('duplicate module definition: ' + name)
        if _C_NONCODE.sub('', text[cursor:start]).strip():
            raise ValueError('declarations between module functions are unsupported')
        parts[name] = text[start:end]
        cursor = end
    if _C_NONCODE.sub('', text[cursor:]).strip():
        raise ValueError('unexpected text after module functions')
    return text[:spans[0][1]], tuple(parts.items())


_INCLUDE = re.compile(r'^[ \t]*#[ \t]*include[ \t]+"([A-Za-z0-9_/]+\.h)"[ \t]*\r?\n', re.M)
_DECLARATION = re.compile(r"""[ \t]*\#[ \t]*define[ \t]+(?P<macro>\w+)(?:[^\\\n]|\\\r?\n|\\.)*\n?
    |[ \t]*(?:struct|union)\s+(?P<tag>\w+)\s*\{(?:[^{}]|\{[^{}]*\})*\}\s*;[ \t]*\r?\n?
    |[ \t]*extern\s+(?P<extern>[^;{}]+);[ \t]*\r?\n?
    |[ \t]*(?:struct\s+\w+|(?:unsigned\s+)?(?:char|short|int|long))\s+\**(?P<function>\w+)\s*\(\s*\)\s*;[ \t]*\r?\n?""", re.X)
# The last form is for a function of the module itself that does not return an int. The harness would
# define an extern one a second time.


def declarators(declaration):
    """[(name, extern declaration of that name alone)] of the text between extern and its semicolon."""
    match = re.match(r'((?:(?:unsigned|signed|register)\s+)?(?:struct\s+\w+|\w+))\s*(.*)\Z', declaration.strip(), re.S)
    if match is None:
        raise ValueError('unsupported extern declaration: ' + declaration.strip()[:80])
    result = []
    for part in match[2].split(','):
        name = re.fullmatch(r'\s*(\**)\s*(\w+)\s*((?:\[[^\]]*\]|\(\s*\))*)\s*', part)
        if name is None:
            raise ValueError('unsupported extern declaration: ' + declaration.strip()[:80])
        result.append((name[2], 'extern %s %s%s%s;\n' % (' '.join(match[1].split()), name[1], name[2], name[3])))
    return result


def shared_declarations(root, shared, text, own=None):
    """The shared part of a module that includes headers, as one of its functions needs it.

    A header of src/ stands in place of its #include line. Only the declarations ``text`` uses stay,
    with those they use themselves, in their order. So a function's compile unit does not change
    when a header gains a declaration for another one, and the linker sees no unused call.
    ``own`` is the function itself: its declaration is for the others.
    """
    def expand(source, seen):
        def replace(match):
            if match[1] in seen:
                return ''
            seen.add(match[1])
            return expand((Path(root) / 'src' / match[1]).read_bytes().decode('latin-1'), seen)
        return _INCLUDE.sub(replace, source)
    return _used_declarations(expand(shared, set()), text, own)


@lru_cache(maxsize=4096)
def _used_declarations(shared, text, own=None):
    source = re.sub(r'/\*.*?\*/', '', shared, flags=re.S)
    # The provers read array bounds as numbers, so a named one is written out.
    sizes = dict(re.findall(r'^[ \t]*#[ \t]*define[ \t]+(\w+)[ \t]+([1-9]\d*)[ \t\r]*$', source, re.M))
    source = re.sub(r'\[(\w+)\]', lambda m: '[' + sizes.get(m[1], m[1]) + ']', source)
    items = []; cursor = 0
    for match in _DECLARATION.finditer(source):
        if source[cursor:match.start()].strip():
            raise ValueError('unsupported shared declaration: ' + source[cursor:match.start()].strip()[:80])
        cursor = match.end()
        if match['extern'] is None:
            items.append((match['macro'] or match['tag'] or match['function'], match[0].strip() + '\n'))
        else:
            items.extend(declarators(match['extern']))
    if source[cursor:].strip():
        raise ValueError('unsupported shared declaration: ' + source[cursor:].strip()[:80])
    words = lambda value: set(WORDS.findall(_C_NONCODE.sub(' ', value)))
    needed = words(text) - {own}; kept = set(); grown = True
    while grown:
        grown = False
        for index, (introduced, item) in enumerate(items):
            if index not in kept and introduced in needed:
                kept.add(index); needed |= words(item) - {own}; grown = True
    return ''.join(item for index, (_, item) in enumerate(items) if index in kept) + '\n'


_SOURCE_NAMES = object()


def _source_unit(root, ref, *, scratch=False, external=False):
    """One extraction path for binary and text readers, before normalization."""
    _, name = split_source_ref(ref)
    raw = source_path(root, ref, scratch=scratch, external=external).read_bytes()
    if name is None:return raw, name
    shared, parts = module_parts(raw.decode('latin-1'))
    if name not in parts:
        raise ValueError('unknown module function: ' + name)
    if _INCLUDE.search(shared):
        shared = shared_declarations(root, shared, parts[name], name)
    return (shared + parts[name]).encode('latin-1'), name


def _normalize_unit(raw, name, names_root):
    unit = to_mechanical(raw, names_root)
    return translate(unit, {identity(name, names_root): 'recovered'}) if name is not None else unit


def read_source(root, ref, *, scratch=False, external=False, names_root=_SOURCE_NAMES):
    """Normalized compile unit: shared prefix + commented definition for path#name.

    Plain paths retain byte-read semantics. The registry defaults to root;
    names_root=None explicitly retains the running repository's registry, as
    former to_mechanical(data) calls did even when reading a copied fixture.
    External absolute candidates need an explicit scratch-only opt-in.
    """
    raw, name = _source_unit(root, ref, scratch=scratch, external=external)
    return _normalize_unit(raw, name, root if names_root is _SOURCE_NAMES else names_root)


def read_source_text(root, ref, *, scratch=False, external=False, names_root=_SOURCE_NAMES,
                     encoding=None, errors='strict'):
    """Preserve Path.read_text decoding/newlines before normalizing identifiers.

    In particular, encoding=None uses Python's actual text-I/O default, and
    decoding precedes name translation (also for multibyte source encodings).
    Module compile units retain their extracted newlines, matching read_source.
    """
    raw, name = _source_unit(root, ref, scratch=scratch, external=external)
    with io.TextIOWrapper(io.BytesIO(raw), encoding=encoding, errors=errors,
                          newline=None if name is None else '') as stream:
        text = stream.read()
    return _normalize_unit(text, name, root if names_root is _SOURCE_NAMES else names_root)
