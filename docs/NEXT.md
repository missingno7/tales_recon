# Current state and next work — 2026-12-31

The deliverable is readable game source with trustworthy behavior. Exact
matching is the preferred verification technique. Keep matched source in
`src/` and platform changes in `port/` and `tools/port_gen.py`. The Amiga
verification build and [SDL3 compatibility port](../port/README.md) both run.
The port still uses the Amiga data model and simulated devices.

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
| Exact C | 149,934 |
| Recovered ASM | 48 |
| Reconstructed ASM | 2,794 |
| Behavioral C, byte-return limitation at 411E and ov14 0412/04A8/0540 | 602 |
| Typed CODE data | 9,327 |
| Compiler-owned data and classified padding | 4,800 |
| Pinned runtime | 5,444 |
| Unresolved | 1,419 |

Of the unresolved bytes, 1,409 are resident and ten are terminal gaps in
ov06, ov10, ov11, ov13 and ov14. DATA accounts for 9,069 typed, 588 runtime
and 2,299 raw bytes. The two unresolved amounts total 3,718 initialized bytes.
Structural file debt (6,680 bytes) and the 34,092-byte zero-fill tail are
separate. Raw bytes are accounting only. Never copy them into the build.

* **RNG.** `resident_F_463E` is the remaining closed-CFG candidate.
  Its 56 bytes remain unresolved by decision. The [candidate](../evidence/blockers/resident_F_463E.c)
  still differs in one XOR operand orientation. All 65,536 input states gave
  the same low D0 word and stored next state in the original and host C.
  See [execution limits](game/audio-and-input.md). Reopen exact work only
  with a new code-generation hypothesis.
* **Audio.** The four channel IRQs, 57D2 and 701A/702E have reconstructed
  assembly proofs. 5FC8, 6000 and 60BC have typed providers. 6A8E remains
  unrooted. Find a real consumer before attempting that span. Keep the four
  byte-return routines behavioral until an independent compiler or ABI lead
  changes the experiment. [Blockers](blockers.json) retain the failed trials.
* **Readability.** The [name registry](../recovery/names.json) contains 379
  functions including OS/runtime entries and 265 globals. The pass of
  2026-12-31 added 21 functions and 25 globals along the played routes.
  Use `tools/rename.py` with a one-line local use per name. The data model
  has 160 whole sprite records and several game tables in place of 574
  cells inside them; the 15 entries left unknown are views into a larger
  record or tables without a proven length. Keep unproven fields mechanical. Many
  per-function files still define `recovered()`. Consolidate only with
  positive object evidence, following [the map module](../src/map/map.c).

## Verification and priorities

[A — behavior, B — recovery support, C — historical reproduction](VISION.md)
are independent. Keep category C off the critical path. The current [route
results](sdl3-port.md#replay-checkpoint-2026-12-31) use WinUAE recordings of
the locked game, among them a won and a lost contest, both endings and every
location game. State, pictures and sound commands agree. Run
`python tools/route_check.py` after every change of the port or the generator.

1. **Sound (A).** The sound commands and the length of every sound the game
   waits for agree ([channel 0](sdl3-port.md#work-time-loops-paced-by-the-a500s-speed)).
   The mixed output has not been compared. Record Paula's register writes of
   the original next to the port's, one frame at a time.
2. **The rest of the code (A).** `python tools/route_coverage.py --missing`
   lists the functions and blocks no route has run. Extend the routes there,
   with `tools/route_pilot.py` to find the inputs. 258 of 288 functions and
   88 per cent of the blocks have run. The rest of the game proper is rare
   cases of the jungle's actors, the photographs and the mountains, and the
   untouched opening.
3. **Native preparation (A).** [native-ready.md](native-ready.md) sorts each
   module into rule and hardware. The computation of the 68000 is not in the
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
```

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
