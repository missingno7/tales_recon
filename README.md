# DuckTales Amiga reconstruction

This repository recovers the Amiga game DuckTales: The Quest for Gold as readable
source whose behavior we can trust. It is the foundation of a later native game,
which gets its own repository, `tales_definitive`.

**What is done.** Almost all of the game is C that the original's compiler turns
into the original's bytes; the sound driver is assembly with the same proof. The
recovered game also runs on a modern system, on an emulated Amiga
([port](port/README.md)). On 21 recorded routes, whole contests among them, it
has the original's state, pictures and sound commands.

**What is open.** 1,299 bytes of code and 2,299 of data have no source; none of
them is needed on a route. Four functions and the random number routine agree in
behavior but not in every byte. Part of the names and files still show addresses.
[The current state](docs/NEXT.md) lists all of it.

**How to check it.**

```powershell
python tools/route_check.py     # the port against the original: state, pictures, sound commands
python tools/paula_check.py     # what reaches the sound hardware, frame by frame
python tools/census.py --check  # the source against the executable
python -m pytest -n 8 --dist=loadscope -m "not regression_serial" tests
```

The first two need the recordings of the original in `build/trace`, which are not
in Git (`python tools/route_check.py --record` makes the first kind again).

Start with [AGENTS.md](AGENTS.md) and [the current state and priorities](docs/NEXT.md).
[The vision](docs/VISION.md) and [proof policy](docs/proof-levels.md) define the
goal and what each proof category claims.

The active authorities are:

- `src/` for reconstructed source;
- `recovery/ledger.json`, with its referenced proofs and unit inputs, for
  ownership and acceptance;
- `evidence/fixture-lock.json` for original input identity;
- `docs/blockers.json` for current blockers;
- `docs/toolchain.json` and `toolchain/` for pinned compiler assumptions.

Generated measurements are in `docs/progress.json`. [Whole-image
accounting](docs/ACCOUNTING.md) keeps every unreconstructed byte visible as
RAW_ORACLE_DEBT, and `tools/behavior.py` reports the same evidence by behavior:
what is exact, what is assembly or runtime library, what is unresolved, and
which platform services game code uses.

```powershell
python tools/behavior.py
python tools/readable.py      # readable view with reviewed names -> build/readable/
python tools/grinder.py facts ov04_F_0536
python tools/census.py --check
python tools/hybrid_image.py --check
python -m pytest -n 16 --dist=loadscope -m "not regression_serial" tests
python -m pytest -m regression_serial tests
```

The local immutable disks in `assets/` and installed historical tools are not
tracked. Analysis needs Python and native Capstone. Historical compilation uses
the existing unattended WinUAE worker (see [worker setup](docs/build-worker.md)).
Scratch, compiler caches and worker directories belong under ignored `build/`.
Canonical re-derivation reads `build/compile-cache` and `build/worker-jobs`, so do
not prune them. Retired material goes to `to_delete/` with a manifest entry.
