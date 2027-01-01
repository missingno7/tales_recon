# Current state and next work — 2027-01-01

**Done.** On 21 recorded routes the port has the original's state, pictures and sound commands, and
on 20 of them its writes to the sound hardware are equal *given 232 chance events that were fitted to the
original's own log*, but for three writes of 1,350,602: 41 of the events are of kinds a measurement
supports (31 late, 8 start, 2 kept), 191 are not (177 lost, 12 sound, 2 half). So the sound proves less
than the rest: [how the events were found and what was measured](sdl3-port.md#paula-every-write-in-every-frame).
The routes contain a won and a lost contest, both endings and every location game. The matched source
is in `src/`, the platform in `port/`.

**Open.** 1,299 bytes of the executable's code and 2,299 of its data are not explained by source
([list](#what-is-not-recovered)). None of them is read on any route. Many names, constants and
files in `src/` still show addresses. 12 per cent of the code's blocks have not run on a route.

**Check it.** `python tools/route_check.py` compares the port with the original on every route,
`python tools/paula_check.py` compares the sound hardware, and the [validation](#worker-loop)
commands prove the source against the executable.

**Order of work** (owner's decision, 2026-12-31): finish and clean this reconstruction first. The
native game is not built here. It gets its own repository, `tales_definitive`, when the work on it
begins, and [native-ready.md](native-ready.md) is what it starts from.

## Target and references

Keep the [locked executable](../evidence/fixture-lock.json). The independently
checked SPS 0299 retail executable differs in two bytes, both in the office
security challenge. All game archives agree. [Version and source survey](versions-and-sources.md)
records the hashes, scope of inspection and limitations of the DOS, ST and
community references. No original source or symbol-bearing build was located.
Four original function names (`LoadIT`, `AllocBM`, `AllocPlane`, `InitAV`) are
bound by the game's own diagnostics. The DOS executable in `assets/dos` is patched.

## Recovery

Recompute with `python tools/behavior.py`. The [accounting](../evidence/hybrid/accounting.json)
separates the following CODE hunk categories.

| Proof or classification | Bytes |
|---|---:|
| Exact C | 149,964 |
| Recovered ASM | 48 |
| Reconstructed ASM | 2,794 |
| Behavioral C, byte-return limitation at 411E and ov14 0412/04A8/0540 | 602 |
| Typed CODE data | 9,327 |
| Compiler-owned data and classified padding | 4,800 |
| Pinned runtime | 5,534 |
| Unresolved | 1,299 |

DATA accounts for 9,069 typed, 588 runtime and 2,299 raw bytes. Structural file debt (6,680 bytes)
and the 34,092-byte zero-fill tail are separate. Raw bytes are accounting only. Never copy them
into the build.

### What is not recovered

| Bytes | Where | What it is, and why it stays |
|---:|---|---|
| 884 | 806C-83E0 | Stream and heap members of the Aztec library: `aputc`, `putc`, `fclose`, `flsh_`, `newstream`, `getbuff`, `malloc`. Library, not game. `aputc`, `getbuff` and `malloc` equal the 3.6a library but for their operands, and `malloc` calls a private `Free` nothing else proves. `putc.o` differs in one pointer subtraction for every option of the 3.6a compiler. The game used the library of another Manx release |
| 56 | 463E | `next_random_number`. The candidate differs in the operand order of one XOR; its results agree for all 65,536 states |
| 67 | 6FD7-701A | Data in front of the last driver routine that nothing addresses |
| 82 | 19F7, 6536, 6589, 6A86 | Pieces of scores no path through any score reaches |
| 28 | 558A, 57C0 | Two routines of the driver nobody calls: enable the sound interrupts, and a shorter VBlank server |
| 26 | 5CC2, 5D74, 5D80 | Ends of driver commands no command value selects |
| 18 | 703C-704E | An assembly routine nobody calls |
| 24 | 0000-0018 | The start header the Manx linker writes |
| 114 | 52 gaps of 1 to 15 bytes | Zeros between tables, scores and at the end of ov06, ov10, ov11, ov13 and ov14: padding or silent data, and nothing tells which |

The raw DATA has its own list, [unrecovered_data.json](../recovery/unrecovered_data.json), with a
reason for each of its 119 spans (`python tools/unrecovered_data.py`). The port has zero in them,
its build stops when the list and the source disagree, and a run stops at a read of one. No route
reads any.

* **RNG.** Reopen exact work on `next_random_number` only with a new code-generation hypothesis.
  The [candidate](../evidence/blockers/resident_F_463E.c) and its [limits](game/audio-and-input.md)
  are recorded.
* **Byte returns.** Keep the four routines behavioral until an independent compiler or ABI lead
  changes the experiment. The stream library points the same way: a Manx release between 3.6a and
  5.0 that is not among the references. [Blockers](blockers.json) retain the failed trials.
* **Readability.** Ten overlays are readable modules with 168 of the 282 exact functions: the jungle,
  caves, photographs, flight, contest, investments, rival, money bin, wealth and the map. They share
  [game.h](../src/game.h), and none but the map has a cell with an address for a name. 114 functions still
  stand alone as `recovered()`: 73 of the resident program, 24 of the start and end, 11 of the mountains,
  5 of the office and one prefix of the jungle. The [name registry](../recovery/names.json) contains 388
  functions including OS and runtime entries and 1,477 globals. 89 globals used outside the data files
  still have addresses for names, most of them in the start and exit code. Use `tools/rename.py` with a
  one-line local use per name.

## Verification and priorities

[A — behavior, B — recovery support, C — historical reproduction](VISION.md)
are independent. Keep category C off the critical path. The [route
results](sdl3-port.md#replay-checkpoint-2026-12-31) use WinUAE recordings of the locked game. Run
`python tools/route_check.py` after every change of the port or the generator, and
`python tools/paula_check.py` after a change of the sound.

1. <a name="paula"></a>**Sound (A).** [Paula's registers](sdl3-port.md#paula-every-write-in-every-frame)
   are equal given the fitted events, but for three writes that come one to four frames later in the
   original. Why is open. `paula_check.py` reports them as differences, so it fails for
   `contest-lost` and `contest-won`. `quit-by-keys` has no register log, and an Amiga's audible output
   has not been compared. No more work is planned here.
2. **The rest of the code (A).** `python tools/route_coverage.py --missing`
   lists the functions and blocks no route has run. Extend the routes there,
   with `tools/route_pilot.py` to find the inputs. 258 of 288 functions and
   88 per cent of the blocks have run. The rest of the game proper is rare
   cases of the jungle's actors, the photographs and the mountains, and the
   untouched opening.
3. **Speed (A).** The computation of the 68000 is not in the
   [work time](sdl3-port.md#work-time-loops-paced-by-the-a500s-speed); the port
   runs 1 to 8 per cent fast. Loading is not modelled on purpose.
4. **Build history (B/C).** Keep the known layout constraints in the build
   materializer. `hybrid_image.py --refresh-all` previously exposed recipe
   drift at `resident_F_291E` (its retained unit predates ASM dependency
   closure). Verify an unchanged unit before considering any refresh.

The older link and boot experiments are recorded in the October history
through `53b92b1`. A successful verification build does not establish a
byte-identical executable or complete gameplay.

## Worker loop

```powershell
python tools/behavior.py
python tools/rename.py        # dry run of reviewed names in the registry
python tools/grinder.py facts TARGET
python tools/behavioral.py TARGET SOURCE        # byte-return widening only; isolated
python tools/boundary_refresh.py                # after every promotion
python tools/declaration_views.py --function TARGET --block
# Write build/workers/NAME/candidate.c, then verify without promoting:
python tools/check_function.py TARGET build/workers/NAME/candidate.c --profile aztec36 --isolated --no-promote
# Promote the unchanged candidate after reviewing the exact result:
python tools/check_function.py TARGET build/workers/NAME/candidate.c --profile aztec36
# Every proof class publishes through one CLI (registry: tools/acceptance.py):
python tools/promote.py CLASS MANIFEST --verify-only   # functions, asm, data, code_data, behavioral, dead_code, mixed
python tools/promote.py CLASS MANIFEST                 # publish: tiered gate, then census and accounting refresh
# Replace accepted sources by a readable module:
python tools/publish_module.py src/SUBJECT/SUBJECT.c --check   # compare with the executable, write nothing
python tools/publish_module.py src/SUBJECT/SUBJECT.c [MORE]    # one gate, one transaction, one strict replay
```

### Readable modules

`publish_module.py` takes whole modules. An overlay module is compiled and linked as one unit, so a
check costs seconds, not minutes for each function. Functions beside a behavioral claim and functions of
the resident program go by the recipe of their accepted receipts.

* A module may include `src/game.h`. Each function is proved with only the declarations it uses, so a new
  declaration changes no other function. Write `long f();` without `extern` for a function of the module
  itself that does not return an `int`.
* `equal_sources` in the ledger lists earlier sources of a function whose compiled result was identical.
  Receipts and DATA proofs that pinned one of them still hold; the strict replay compares the results.
* DATA providers quote accepted source letter by letter. The quoted text of a replaced source is kept in
  `evidence/quoted-sources/` with its digest, and counts only while the ledger lists it as an equal source.
* Replaced files move to `to_delete/replaced-by-modules/`.

Some pins still stop a replacement, because a proof of another class names the source and nothing derives
it again. The office, the mountains and the start and end wait for that:

| Function | Named by |
|---|---|
| `ov13_F_02BE` | the witnesses in the layout hash of the sound catalogue (`audio_h1_catalogue.py`, `audio_h1_provider.py`) |
| `ov08_F_1F4C` | `register_calibration` in the proofs and `accepted.json` of the reconstructed assembly |
| `ov04_F_037E`, `ov04_F_1E36`, `resident_F_7B24` | `runtime-natural-members.json` and `runtime-glue-tail.json` |
| `resident_F_4376`, `resident_F_3674`, `ov04_F_1E36` | three proofs of reconstructed assembly |

Teach `consumer_rebinding.py` to derive these again. The three modules are written and were equal to the
executable when they were compared; they lie outside Git in `build/native2/ready/`. The drafts of the
resident program in `build/native2/resident/` have not been compared as a whole.

`tools/difftest.py` cannot lay out a record that holds a pointer. Since the modules use whole records, two of its
tests find no function to run and skip. Teach it pointers before it is used for new proofs.

After a module, run `python tools/boundary_refresh.py`, relink with `python tools/game_build.py --build`,
configure and build the port, and run `python tools/route_check.py`. `tools/port_gen.py` has a few reviewed
rules for the host's byte order that name a struct or a statement of one function: a renamed field needs
its rule renamed.

Workers are Codex sessions (`build/workers/NAME`) or Agent subagents. Each
gets one target and a task card, as AGENTS.md describes. The supervisor owns
all canonical writes. Read `docs/COMPILER_LEARNINGS.md` before writing C.

Validation at tooling and promotion boundaries:

```powershell
python tools/census.py --write
python tools/census.py --check
python tools/hybrid_image.py --check
python -m pytest tests -n 16 --dist=loadscope -m "not regression_serial" -q
python -m pytest tests -m regression_serial -q
```

Canonical re-derivation reads ignored `build/compile-cache` and
`build/worker-jobs` (producer jobs found by receipt hash). Prune neither.
A cold cache means re-running the WinUAE worker.

Gate cost is a first-class concern. A strict derivation re-validates every
accepted proof from scratch, and many tests run one against the real
repository. Profile with `--durations` before adding another real-repo test.
Prefer synthetic fixtures for mechanism tests. Keep real-repo replays to the
few that guard canonical results.

Each accepted proof's validation is memoized under ignored
`build/validation-memo/` (`tools/validation_memo.py`). A row is reused only
when every file its validator read, its explicit context and the validator's
tools import closure hash identically; any change re-validates. With a warm
memo `census --check` takes about 14 s (148 s cold) and `hybrid_image.py
--check` about 34 s (147 s cold). The memo is JSON only and is safe to delete.

Validation cost fixes (2026-10-17, measured on 600 DATA providers): each
producer job is audited once per validation scope, not once per provider
(DATA class cold: about 2 h to 7.4 s); `game_image.game()` returns the
fixture-locked image without a census derivation; publishers hash the input
closure once per validated stage instead of around every read; the DATA
snapshot identity handles each batch once (20.3 s to 3.8 s per call). A DATA
verification pass went from 1 h 41 min to 84 s and `check_function --isolated`
from about 60 s to 18 s. Compiles go through `tools/vamos_backend.py`
(TALES_COMPILE_BACKEND=auto): byte-identical to WinUAE on 58 float-free corpus
items and the whole-game link, about 4x faster per compile and parallel;
float/double sources and any compile that opens a math library use WinUAE.

Known tool-hash coupling that remains (2026-10-16). Compiler identities and
cache keys embed the source hash of `compiler_oracle.py`
(`same_overlay_export_extractor_sha256`, resident interface
producer/extractor). Editing that file therefore re-keys overlay trials and
stales the ov04 padding recipe (run `tools/padding_refresh.py`, about 1 min).
The cached-artifact gate now treats these hashes as provenance, because
exact re-extraction runs on every read. Dropping them from new identities
would re-key the whole compile cache once. Do that only together with a
planned cache rebuild.

## Retired 2026-10-16

- The per-batch ASM promoters `promote_driver_asm.py`,
  `promote_callback_asm.py` and `promote_frameless_asm.py`. They are replaced
  by `promote.py asm`.

## Retired 2026-10-15

These moved to `to_delete/` (see its manifest). Git history keeps them too.

- Supervised Haiku fleet: `fleet.py`, `fleet_regions.py`, `docs/fleet.md`.
  The function frontier is drained, and every remaining target is blocked
  above. Its compile-queue, file-lock and resident-recovery tests live on in
  `test_compile_queue.py` and `test_resident_recovery.py`. Its worker
  lessons are now an appendix of `COMPILER_LEARNINGS.md`.
- Local-LLM proposer stack (`local_*`, `model_proposer`, GPU telemetry).
  It produced zero promotions (LOCAL-GRINDER-QUALITY-001).
- DOS secondary-oracle pilot (`dos_*`, `evidence/dos`, its docs). The
  executable stays in `assets/dos` as a possible behavior cross-reference
  for the port.
- ov11 cycle-gap and frontier audits. ov11 is now exact.
- Stale docs: the consolidation checkpoint, the grinder narrative, the
  recovery-planning note, and the placeholder overlay READMEs.
