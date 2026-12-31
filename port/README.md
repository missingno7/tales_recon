# DuckTales — the SDL3 port

One executable, `ducktales`, that plays DuckTales: The Quest for Gold on a modern
system. It runs the reconstructed game - the code `tools/game_build.py` builds for the
Amiga, unchanged - on an emulated Amiga: the game still builds its own View and
bitplanes, installs its VBlank server and input handler, and calls graphics, layers,
intuition, exec and dos; the platform below turns that into an SDL3 window, input and
files. Design: [../docs/sdl3-port.md](../docs/sdl3-port.md).

## How it is put together

```
src/ (recovered sources)
   |  tools/game_build.py stages the Amiga build's translation units (build/game/)
   |  tools/port_gen.py translates them -> build/port-gen/ (never committed),
   |  tools/asm_port.py the reconstructed 68000 assembly and its tables:
   |    16-bit types kept (int -> int16_t ...), the DATA hunk at its original layout
   |    (data_hunk.c), port/override/ units swapped in
   v
ducktales.exe = game + emulated Amiga (port/*.c) + SDL3
```

| File | Part |
|---|---|
| `amiga.h` | Amiga OS structure layouts as the game sees them (2-byte alignment, 4-byte pointers) and the platform interface |
| `run.h`, `run.c`, `include/duck_run.h` | one run: the game's memory, its clock (one tick per PAL frame: Paula, VBlank servers, inputs) and its waits. |
| `proof.c`, `duck_proof.h` | what a checked run is given and writes: seeds, the original's pace, chance events, Paula's writes |
| `guard.c` | a run stops at the first read of initial data that is not recovered |
| `main.c` | record/replay, state dumps, SDL3 window, sound output, presentation and keys |
| `adf.c` | the two original disk images (OFS), mounted as DT1: and DT2: |
| `os_exec.c` | memory (AllocMem and the OS structures from the run's arena with exec's Allocate/Deallocate), lists, ports, input.device, interrupts, libraries |
| `os_dos.c` | Open/Read/Seek/Close/Delay and the DOS volume list the game walks |
| `os_graphics.c` | graphics and layers on planar bitmaps: blits (minterms, masks), lines, fills, text, View/copper |
| `os_misc.c` | intuition and icon as far as the game uses them |
| `runtime.c` | Aztec runtime pieces bound by name (segload/freeseg: everything is linked in) |
| `m68k.h`, `m68k.c` | what the translated 68000 assembly (`tools/asm_port.py`: audio driver, Paula interrupt handlers, VBlank server, colour cycling) runs on: registers, condition codes, the registered guest memory (big-endian tables; an access outside it is a verification fault), entries from C and from interrupts |
| `paula.c` | the custom chip registers and Paula's four DMA sound channels, one frame at a time on the game's clock, pushed to an SDL3 audio stream |
| `asm_ports.c` | kprintf (the one assembly routine with a hand-written port version) |
| `override/*.c` | port versions of the few game functions the port cannot run as recovered: the Aztec startup and exit (inline assembly), the blitter plane union, two little-endian file-field readers. Hardware register reads are translated (`port_gen.py hardware_reads`), not overridden |
| `include/aztec.h` | the Aztec C data model for the generated game code |
| `ffp.c` | the 68000's `float`: Motorola FFP with the results of the ROM's mathffp.library (`tools/ffp_check.py`) |
| `work_time.c` | the time the A500 spends on drawing, charged from counts of the drawing |

## Build

MinGW-w64 **i686** gcc and CMake (`C:/msys64/mingw32`), SDL3 3.4.16 MinGW package
(`SDL3_ROOT` in `CMakeLists.txt`), and a Python with `pycparser` for the
generator (`tools/aztec_int.py` writes Aztec's 16-bit arithmetic out). The Amiga build must have been staged first:

```
python tools/game_build.py --build
cmake -S port -B build/port -G Ninja
cmake --build build/port
```

## Run

Put `ducktales.exe` and `SDL3.dll` next to the two original disk images (`*.adf`), or:

```
ducktales.exe [--data DIR] [--log] [--wav FILE] [--headless] [--strict] [--ticks N]
              [--record FILE] [--replay FILE] [--dump DIR:FROM:EVERY] [--shot FILE.bmp:TICK ...]
              [--pictures N] [--font FILE] [--timing FILE] [--control]
              [--paula FILE] [--pace FILE] [--hardware FILE]
```

Arrow keys move the joystick; Space, Ctrl or Enter is fire; the other keys reach the
game's own input handler as Amiga raw keys (the joystick keys did too, and the game then saw
each press twice). `--wav` records the sound output. `--log` writes
OS calls and the game's own kprintf messages to stderr (otherwise to `ducktales.log`).

A run is a function of its inputs (docs/sdl3-port.md, "Determinism"): `--record FILE` writes
every external input (joystick, fire, keys, RNG seeds) and the sound commands, timed in poll
frames (the steps of the game's input reading); `--replay FILE` plays such a log - also one
`tools/game_boot.py` recorded from the original in WinUAE. `--headless` runs without window,
sound device or real-time pacing, `--ticks N` ends after N frames, `--dump DIR:FROM:EVERY`
dumps the DATA/BSS hunk at poll frames for `tools/game_compare.py --port`, `--shot
FILE.bmp:TICK` saves the picture at a tick. `--pictures N` adds the shown bitplanes and colours
at every Nth poll frame to the dumps, `--font FILE` draws text with glyphs taken from the
reference ROM (`tools/topaz_font.py`; ignored folder only), `--timing FILE` writes the tick of
every poll, wait and sound with the drawing counted so far, `--control` lets a program play over
stdin and stdout (`tools/route_pilot.py`). `--paula FILE` writes every register write of the sound driver,
`--pace FILE` keeps the original's frames and `--hardware FILE` its chance events
(`tools/paula_check.py`). A guest memory access outside the game's memory
is a fault: logged, exit status 3, and `--strict` stops the run at the first. A host crash
is logged (`CRASH:` with the tick and poll frame) and ends the `--record` log with a `crash`
line; the log is written unbuffered, so it survives.

## Status

Plays the whole contest: title, office, investments, map, flight, the four location games, the
Money Bin, bank settlement, rival, both endings and the credits. The recorded routes agree with
the original in every sound command, game value and compared picture
([checkpoint](../docs/sdl3-port.md#replay-checkpoint-2026-12-31)); check a build with
`python tools/route_check.py`, and the sound with `python tools/paula_check.py`
([results](../docs/sdl3-port.md#paula-every-write-in-every-frame)). Speed follows the A500 to a few per
cent, loading is faster. This port stays what it is: the way to run and check the reconstruction. The
native game gets its own repository ([native-ready.md](../docs/native-ready.md)).
