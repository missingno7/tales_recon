# SDL3 port: design

Goal (user decision 2026-10-18): one executable that plays DuckTales: The Quest for Gold
on a modern system, built from the recovered source. The port is a thin layer: the
reconstructed game runs unchanged on an emulated Amiga, and the platform below turns what
the game asks of the Amiga into an SDL3 window, input, audio and files. `src/` stays the
recovered program (and keeps building the Amiga executable through `tools/game_build.py`);
port behaviour lives in `port/` and `tools/port_gen.py`, never in `src/`. Same shape as
duke1_recon's port.

## Shape

```
src/ (recovered C, typed DATA providers, CODE-data and reconstructed assembly)
   |  tools/game_build.py materializes the accepted sources into translation units
   |  (entry names, runtime-name bindings, DATA providers, BSS reservations) - the same
   |  input the Amiga oracle build compiles
   |  tools/port_gen.py translates them -> build/port-gen/ (never committed)
   v
ducktales.exe = game (generated) + port/override/ + emulated Amiga (port/*.c) + SDL3
```

| Part | What it is |
|---|---|
| `port/amiga.h`, `port/os.h` | the contract: the OS structures as the game sees them and the platform functions the OS emulation calls |
| `port/os_*.c`, `port/adf.c` | the emulated Amiga: graphics/layers/intuition calls on a planar bitmap model, exec memory, lists and interrupts, DOS files on `DT1:`/`DT2:` |
| `port/run.c`, `port/include/duck_run.h` | one run of the game: its memory, its clock and its waits (below) |
| `port/proof.c`, `port/duck_proof.h` | what a checked run is given and writes: seeds, pace, chance events, Paula's writes |
| `port/guard.c` | stops a run that reads initial data nobody has recovered |
| `port/main.c` | record and replay, state dumps, window, sound output and keys |
| `port/override/*.c` | port versions of game functions that reach hardware through raw pointers or swap bytes for the 68000 |
| `tools/asm_port.py`, `port/m68k.*`, `port/paula.c` | the RECONSTRUCTED_ASM modules (audio driver, Paula IRQ handlers, VBlank server) translated instruction by instruction, and the Paula they drive (below) |
| `tools/port_gen.py` | mechanical translation of the staged translation units (below) |

## Same source, mechanical translation

`port_gen.py` translates the staged C units of `game_build.py` (the exact code the
verified Amiga build compiles) so the C stays Aztec C 3.6:

* the data model stays explicit: `int` -> `int16_t`, `unsigned` -> `uint16_t`, `short` ->
  `int16_t`, `long` -> `int32_t`; `char` stays as Aztec has it (signed);
* the port is a **32-bit (i686) build**, so pointers stay 4 bytes and records that hold
  pointers keep the Amiga layout; structures use the Amiga's 2-byte alignment;
* absolute hardware accesses (`*(unsigned short *)0xdff004`, `0xbfe0fe` ...) become
  `amiga_read16/amiga_write16(address)` calls into the emulated chips;
* OS glue calls (`F_h00_8A46` = BltBitMap ...) bind to the platform functions of the same
  OS names; c.lib runtime members (`strcpy`, `sprintf` ...) bind to host libc or to
  `port/` equivalents where Aztec semantics differ (16-bit `int` in `printf` formats);
* `int` arithmetic is written out in 16 bits (`tools/aztec_int.py`, with pycparser). The host
  promotes `int16_t` and `uint16_t` to its own signed 32-bit int, so `r - 10` of an unsigned 1
  is -9 there and 65527 on the 68000. Every width- or sign-sensitive result gets a cast to its
  Aztec type; the rules are the pinned compiler's, probed in `tests/test_aztec_int.py`;
* `float` is a Motorola FFP number, its 32 bits as the 68000 holds them. Operators become calls
  of `port/ffp.c`, which gives the results of the ROM's `mathffp.library` bit for bit
  (`tools/ffp_check.py` ran 6.4 million operations of both side by side);
* a call without a declaration yields the low 16 bits, as Aztec takes D0.W;
* a local `char` array has eight spare bytes on both sides. The game writes one byte past a line
  buffer, which on the 68000 hits a zero byte or a hole of the frame;
* typed CODE-data assembly (audio scores, envelopes, selectors) becomes C byte arrays with
  the same big-endian bytes and a relocation list for its pointers.

## Byte order

The 68000 is big-endian, the host little-endian. Values the game computes and stores in C
variables are host order and need nothing. Byte order matters only where bytes enter or
leave the game as data:

* binary records read from `DT1:`/`DT2:` files into typed structures (the archive loader's
  binary record kind, `.as` sample headers) - converted where they are loaded, per record
  type, in the platform/override layer;
* CODE-data tables read by the audio driver - kept big-endian and read through `be16/be32`
  in the driver override;
* any access that views a word through a byte pointer (or the reverse). The audit of
  2026-10-18 went through every such view in the generated code once; `port_gen.py`
  handles each kind and lists what it did under `byte_order` in
  `build/port-gen/port-gen-report.json`:

| Kind | Example | Port rule |
|---|---|---|
| `#define` alias inside a scalar | `G_h01_0971` = low byte of the int `G_h01_0970` | `byte_order_aliases`: the offset moves to the host byte |
| separate name inside a scalar | the LZW decoder stores a 16-bit code in `G_h01_A9C2` and reads `G_h01_A9C3`; `A7D8` = low word of the long `A7D6` (7 names) | `access_widths` + `interior_aliases`: every unit's extern declarations give each name's access width; a name inside a wider scalar is placed at the host position of its bits in `data_hunk.c` |
| cast of a scalar's address | `((char *)&i)[1]`, `((int16_t *)&b)[0]` | `scalar_views` -> `BE_VIEW(T, x, k)` (`aztec.h`): `_Generic` flips the index only when `x` is an integer scalar wider than `T` |
| structure naming one byte of a word | ov10 cave cells `{char pad; char bits;}` over an int; ov11 animation descriptors read byte +5 of the int `word4` | `WORD_BYTE_PAIRS` (reviewed list): the two byte members are swapped |
| `char *` to a word, tested by index | `draw_cave_cell_scene` tests `p[1] & 1` of a cell word: no warning of the neighbouring pit | `WORD_BYTE_INDEXES`: the index moves to the host byte |
| byte behind padding inside a word | `jg_draw_moving_object_segment` reads the vine's colour at +31, the low byte of the word at +30: black vines | `WORD_BYTE_TAILS`: the byte member moves before the padding's end |

  The last two were missed by the audit and found on the routes of 2026-12-31. An override in
  `port/override/` is not translated, so it has to apply these rules itself.

  Reviewed and left alone: byte arrays used only by address (`motion`, `prefix`, `pad18`
  passed to functions), record tables viewed through different structures with the same
  field widths, `sscanf("%d")` into `Slot.text` (an int written and read as an int),
  `Rec.kind` (bytes everywhere), OS structures (Node, BitMap, Preferences). The game's
  input handler reads byte 7 of an InputEvent (the low byte of `ie_Code`): the platform
  must write the event in that view.

A state dump of the port is the DATA/BSS hunk as the port holds it: original offsets, host
byte order. `tools/game_compare.py --port` reads each typed global of
`recovery/data_model.json` through its type (numbers by value, pointers never), so it
compares directly with WinUAE state dumps.

## Determinism: one clock, inputs at the game's input reads

A run owns everything it changes (`port/run.h`): the DATA hunk, the driver's tables, the memory
`AllocMem` gives out, the emulated chips and files, and the thread the game executes on. That thread
and the caller never run at once. There is no timer thread, no audio callback into the driver and no
lock. The generated game finds its cells through the run (`own_cells` in `port_gen.py`). The game's clock is one tick per PAL frame (71051 colour clocks, 20.0318 ms)
and advances only when the game waits for time (`Delay`, `WaitBOVP`, and busy-waits on
interrupt state). A tick runs, in order, Paula for one frame (its block interrupts run the
driver) and the VBlank servers. Live play paces ticks to real time; `--headless` does not.

What reaches the game from outside (measured from the code, 2026-10-18):

| Input | Where | In the replay log |
|---|---|---|
| joystick and fire | `poll_controller_and_keyboard_input` reads JOY1DAT and CIA-A PRA | `joy`, `fire` |
| keys | the input handler (`input.device`), drained by the same poll | `key` (raw code, bit 7 = release) |
| RNG seed | `seed_random` stores VPOSR + `game_frame_tick` | `seed` (the stored value) |
| time | `Delay`, `WaitBOVP`; busy-waits on the audio driver's channel-0 state `G_h01_2A16` ("until the sound ends") and on `game_frame_tick` | the clock itself |

Nothing else in the game reads interrupt-driven state. VPOSR holds LOF (bit 15) and V8 (bit
0), not the line number, so the seed is 0x8000 + `game_frame_tick` (+1): the frames spent
before the difficulty choice.

**The time base: poll frames.** The 68000 spends frames drawing, decompressing and loading;
the port spends none. Inputs timed in frames therefore reach the two machines in different
states. Inputs, checkpoints and the end of a replay are instead timed in *poll frames*, the
steps of the game's own input reading: a poll starts a new poll frame when the game has waited
for time (`Delay`, `WaitBOVP`) since the current one began, or when it also polled in the frame
just before (a loop polling every frame while a sound plays). Work that spans frames does not,
on either machine. The port counts them in `platform_poll` (called by the first input register
the poll reads - it reads the fire bit before JOY1DAT); `tools/game_boot.py` counts them on
the original with breakpoints at the poll, `Delay`/`WaitBOVP` glue and the VBlank server (below).
Busy-waits get one frame per pass from `port_gen.py` (`spin_waits`; a loop whose body already
waits keeps its own pace) through `platform_spin_frame`, which is not a game wait.

The port runs the recovered input poll and `seed_random` unchanged: `port_gen.py` turns their
16-bit dereferences of custom chip and CIA addresses into `amiga_read16`, so JOY1DAT, CIA-A PRA
and VPOSR are register reads of the emulated chips (`hardware_reads`). Replay hands VPOSR the
recorded seed minus the game clock, so `seed_random` computes the recorded seed itself.

No rule depends on an address. AllocMem and the OS structures the game sees come from the run's
arena with exec's algorithm, and the DATA hunk owns every cell the runtime knows by name (`_numdev`,
`GfxBase`, `DOSBase`, `_argc` ...: `RUNTIME_CELLS`) and every link-only stub cell. Playing a run at
another address showed the one place where the port broke this: the driver takes halves of a score's
address as numbers in a pitch slide. They now come from the address the score had in the original
(`SCORE_ADDRESS_HALVES` in `tools/asm_port.py`). Guest memory is registered (`m68k_memory`); an access outside it
is a verification fault (`platform_fault`): logged, exit status 3, and `--strict` stops the run.

`ducktales --record FILE` / `--replay FILE` (text, poll frames):

```
# from tools/game_boot.py: WinUAE inputs at the poll frame that read them
1015 fire 0001
1016 fire 0000
0 seed 8000
0 seed 8aa6
1 sound 0001
1015 sound 0000
1082 end
```

`sound` lines (the sound commands the game issued) are events for comparison; replay ignores
them. `--dump DIR:FROM:EVERY` dumps the DATA/BSS hunk at the first poll of every EVERY-th poll
frame, with the guest regions in `state-layout.json`; `--shot FILE.bmp:TICK`; `--ticks N`.

**The original and the build, driven the same way.** `tools/game_boot.py run --poll-dumps N`
drives WinUAE by events instead of frame steps: it runs to the next watched entry - the input
poll, `seed_random`, `play_sound`, the `Delay`/`WaitBOVP` glue, the VBlank server - and acts
there: at a poll that starts a poll frame it injects the inputs due (the poll reads them at
once - measured: fire injected at the entry is in the poll's result), counts it and dumps every
N-th; at `seed_random` it takes (or pins) the seed exactly; at `play_sound` it records the
command. Frames without polls run at emulation speed. (A frame step cannot do this: with a
breakpoint armed, WinUAE's frame steps run past their target line, and its memory watches do
not fire during frame steps; debugger stops do not change the emulation.) With `--input` (a
frame-stamped script) a run writes `port-replay.log`; with `--replay LOG` it is driven by a log,
so one log drives the original, a build and the port.

## Replay checkpoint 2026-12-31

`python tools/route_check.py` replays every route of `evidence/trace` and compares it with the
original. A route file holds the inputs, seeds and sound commands as the locked game wrote them
in WinUAE. With the run's dumps in `build/trace` the state and the pictures are compared too;
`--record` makes those dumps again.

| Route | Poll frames | PAL frames of the original | Sound commands | States | Pictures | What happens |
|---|---:|---:|---:|---:|---:|---|
| `money-bin` | 1,082 | 5,995 | 23 | 43 | - | title, office, Money Bin |
| `jungle` | 3,905 | 25,996 | 1,759 | 390 | - | flight to the Congo, idle there |
| `caves` | 3,912 | 29,994 | 1,680 | 39 | - | flight to the Siberian caves, idle |
| `photography` | 4,081 | 29,991 | 1,776 | 40 | - | flight, no photograph taken |
| `mountains` | 4,127 | 29,998 | 1,687 | 41 | - | flight, idle on the mountain |
| `first-journeys` | 1,115 | 30,208 | 727 | 223 | - | coin bonus, a cave and a photograph session won |
| `contest-won` | 2,396 | 114,166 | 1,072 | 479 | - | hard: shares, transmitter and its failure, caves, both settlements, won, credits |
| `contest-middle` | 4,649 | 107,101 | 3,772 | 929 | 464 | standard: shares, seven flights, caves, photographs, won 20,537 to 14,000 |
| `contest-lost` | 4,721 | 83,698 | 2,100 | 944 | 472 | easy: crashes, race with the rival, lost games, contest lost, a new one begun |
| `jungle-won` | 1,106 | 14,466 | 550 | 221 | 110 | the Congo crossed |
| `jungle-won-short` | 1,055 | 14,736 | 358 | 211 | 105 | the Okeefadokie Swamp crossed |
| `jungle-lost` | 662 | 13,950 | 321 | 132 | 66 | three falls, past the right end of the level |
| `mountain-won` | 2,190 | 22,087 | 1,072 | 438 | - | the Valley of Gold climbed |
| `mountain-lost` | 2,418 | 21,735 | 1,123 | 483 | 241 | three falls there |
| `office-keys` | 336 | 3,326 | 8 | 67 | 33 | keyboard: sound switch, pause reopened by the held key |
| `quit-by-keys` | 269 | 3,962 | 9 | 53 | 26 | keyboard: pause and back, Esc answered N, then Y, credits |
| `random-play-1` | 3,283 | 48,675 | 2,163 | 656 | 328 | standard, random inputs: a cave, a mountain |
| `random-play-2` | 3,456 | 40,469 | 2,069 | 691 | 345 | hard, random inputs: mountains |
| `random-play-3` | 3,006 | 75,728 | 1,610 | 601 | 300 | easy, random inputs: mountain, cave, photographs |
| `random-play-4` | 3,146 | 49,195 | 2,719 | 629 | 314 | hard, random inputs: jungles |
| `random-play-5` | 3,216 | 44,144 | 2,372 | 643 | 321 | standard, random inputs: jungles |
| all | 54,131 | 809,620 | 28,970 | 7,953 | 3,125 | |

Every sound command came at the same poll frame. At every state no game value differs, and
every picture is identical in all five planes and 32 colours.

* **State** is the whole DATA hunk, 46,044 bytes. Typed values are compared by type, floats by
  their FFP bits. Every other word must read the same under one byte order that holds for the
  whole route. Before this date only the typed 8,139 bytes were compared, and the report did
  not say so. Reported apart: what interrupts step once a frame (audio driver, colour cycle, tick),
  addresses outside the DATA hunk, file handles, runtime cells, and 526 words of initial data
  that are not recovered, so the port has zero there. No route reads one ([below](#initial-data-that-is-not-recovered)).
* **Pictures** are the bitplanes and colours of the displayed bitmap at every tenth poll frame.
  The port draws text with the reference machine's topaz for this (`tools/topaz_font.py`,
  `--font`); without it the port draws SDL's font.
* **Not compared:** heap objects other than the two bitmaps, the mixed sound behind Paula's
  registers, and the time between two polls. The sprite of the mouse pointer and the border are not modelled.

How far this reaches: the routes run 258 of the 288 translated functions and 8,477 of 9,621 basic
blocks, 88 per cent (`tools/route_coverage.py`; the five older routes alone: 199 functions and
50 per cent). A block no route runs is recovered code nobody has compared. What is left is the
start and exit code, memory reports and error messages, disk changing, and rarer cases of the
jungle's actors, the photographs and the mountains (`--missing` lists them).

The routes were found by letting a program play the port (`tools/route_pilot.py`, `ducktales
--control`), which runs a contest in ten seconds. The five random plays were chosen from 81 for
the code they add. Its log then drove the original, and only the
original's own log and dumps are the reference. WinUAE runs these with `--warp`: the same emulated
run (30,000 frames byte-identical with and without) in a third of the time.

What the new routes found in the port, each fixed at its cause:

| Seen on the original | Cause in the port |
|---|---|
| another plane course, from the first random number on | 32-bit `int` promotion (above) |
| the plane's speed off in the last bit | IEEE floats instead of FFP |
| falling off the log in the jungle | an undeclared function's undefined upper register half |
| no camera scroll in the jungle: the player walks out of the picture | the 26-byte table of camera stops at 1300 was missing from the recovered DATA; now `resident_data_1300` |
| no warning beside a cave's pit, black vines | byte order (above) |
| a hint missing from the guide's page | a line buffer written one byte too far |
| the background's left edge in the jungle | `BltBitMap` clipped where the blitter runs into the next row |
| a crash behind the end of the jungle | `ov11_F_4610` loads through a record that was never started |

## Paula: every write in every frame

`play_sound` numbers agreeing says little about what is heard. `python tools/paula_check.py` therefore
compares what the sound driver writes to the hardware: DMACON, ADKCON and the AUDx registers, in order,
frame by frame. `tools/game_boot.py --paula` recorded the original's writes on the routes; the port
replays each route at the original's pace (`--pace`: every poll and every sound command in the
original's frame), so loading and the 68000's computing take the original's time. The state and the
pictures are compared in the same run, the driver's own state included.

Result of 2026-12-31 on 20 of the 21 routes, 797,010 frames of the original: *given the 232 fitted
events below*, all of 1,350,602 writes are equal, in the same frame and order, but for three that come
one to four frames later in the original: one in `contest-lost`, two in `contest-won`. No event
explains them, and the check reports them. Every picture is identical, and every value of the state but
the driver's block counters. In seven routes these are one or two blocks apart for some dumps, or one side has
already begun to count again from the top (32,766). A block then ends close to a dump. Such places are
listed in the route's file (`count`): they are differences that are known, not explained one by one. The
check fails when one appears, moves or goes.
`quit-by-keys` has no recording: its keys do not arrive the same way twice ([trace.md](trace.md)).

**Chance events.** Some things depend on where the beam stood, to a few raster lines, or on what the
interrupted program was doing. No rule decides them, so they are inputs of a run like the random seeds:
`evidence/trace/ROUTE.hardware`, 232 for all routes. Kinds with a measurement behind them: 31 late, 8 start, 2 kept. Without one: 177
lost, 12 sound, 2 half. The docstring of
`paula_check.py` describes the kinds. `--find` derives them from the original's log: at a difference it tries the events that could be
the cause and keeps the one that makes the writes agree. So they are fitted to the log they are then compared
with, and prove less than recorded inputs like the seeds. `--find` is for a new recording only; no check
and no test runs it. This is what supports the events:

* The driver switches a channel on and clears its old interrupt request a few instructions later
  (`resident_driver_58BC`). A first word fetched in between loses its interrupt ("lost"), and the sample
  then plays exactly once more. That follows from the code; no single case was measured.
* One WinUAE run recorded the beam at every VBlank server and every interrupt of channel 0 on
  9,756 frames of `random-play-5` (2026-12-31). The server normally begins 1,789 clocks into the frame.
  At frame 9,431, where the fit had asked for a server held up by 3,000 to 6,000 clocks ("late"), it
  came 4,691 clocks late. 19 of the 9,756 frames were that late.
* The same run shows a channel's first word 600 to 2,400 clocks after the server; the port takes 1,200
  always. Where a sample's block ends that close to a dump, its block counter is one off. "start" gives
  the measured range to the sample.
* In `contest-middle` a note did not begin at all: its interrupt was missing, and the next one came 1.6
  frames later. A second WinUAE run with the beam showed why. The driver switches a channel off for one
  frame before a new note. Here Paula had not come to rest, and the old sample went on and ended exactly
  the one frame later that it had stood still ("kept"). The port does the same with the recorded event.
* "sound" and "half" mean that `play_sound` was interrupted by the server, "rest" that the driver starts
  a noise with what the interrupted program had in a register. These are not measured.

What the comparison found in the port, each fixed at its cause:

| In the original | Cause in the port |
|---|---|
| noise | the generator's state fell to zero: its word was swapped between the C code and the driver (`BIG_ENDIAN_WORDS`) |
| the noise after a change of scene | the 68000's X flag, left by the caller, enters the first step |
| a tune ends before its scene goes | loading takes no time in the port, so the samples were freed under a playing sound (`platform_finish_sound`) |
| a pitch slide | it depended on where the host put the score (above) |

The mixed output behind the registers is the port's own: there is no recording of an Amiga's output to
compare it with.

## Initial data that is not recovered

2,887 of the 11,956 bytes of initial DATA have no value in the port: 2,299 raw ones and 588 of the
runtime's, which the host's runtime replaces. `recovery/unrecovered_data.json` names each span, who
could reach it and why it stays. The build stops when that list and the generated data disagree, and a
run stops at a read of such a byte (`port/guard.c`; the game's and the port's loads are instrumented).
All 21 routes run without one. The camera stops of the jungle were such a table once.

## Verification: what is proven, and how to find the first divergence

Measured 2026-10-18 with `evidence/trace/title-to-money-bin.json` (title, office, Money Bin,
difficulty choice, company/location setup, contest screen; 6,000 emulated frames = 1,082 poll
frames, turbo floppy). One log, `title-to-money-bin.poll.log`, recorded from the original,
drives all three machines.

| Claim | Evidence | Result |
|---|---|---|
| The original replays identically across fresh WinUAE sessions | fixed emulated start (`START_CCK`), frame-stepped and poll-driven runs | identical: CPU and beam on every frame, every dump, the same seeds; three poll-driven sessions wrote the same log |
| The log replays the original exactly | the original driven by its own poll-keyed log (`--replay`) | the round trip reproduces the log: same inputs, poll frames, seeds, sound commands |
| The port replays exactly | the log replayed twice; a live run recorded and replayed | byte-identical: 1,082 dumps (one per poll frame) and screenshots |
| Original vs SDL3 port | the log, a dump at every poll frame (`game_compare.py --port --events`) | **sound commands 23/23 identical (same commands, same poll frames); 1,009 of 1,018 typed globals identical at all 1,082 checkpoints.** The other nine are the audio driver's state (below) |
| Original vs reconstructed Amiga build | the log (`--replay`), every 25th poll frame | sound commands 23/23 identical; 964 of 978 globals identical at all 42 checkpoints; the rest are pointers (compared by value - the build's link layout differs) and the same audio-driver state |
| A wrong rule is caught and located | mutation `% 37` to `% 36` in the treasure assignment (port) | against the original: exactly `location_records` and `location_treasure_slots` differ, from poll frame 1,054 (the first poll after the reseed that shuffles them) to the end; everything else as before |
| A replay proves only what it runs | mutation `>= 35` to `> 35` in `wrap_location_index` | not exercised by this script: no difference |

How the comparison reads state (`tools/game_compare.py`): every typed global of
`recovery/data_model.json` through its type - numbers by value (the port's in host order),
pointers by what they point at (an offset in the DATA hunk, the one region both machines lay
out alike), two addresses elsewhere as *incomparable* (listed, never counted as a match),
a number never as an address; the three dos.library file handles as open/closed; the Aztec CLI
startup's argument cells and device table (`_argc`, `_argv` ...) listed as launch environment,
since the port starts without a CLI. Every category is printed in the report.

What still differs, and why:

* **The audio driver's own state** (block countdowns, sample cursors, the channel-0 stream
  pointer): audio advances with real frames, and at the same poll frame the original has spent
  more frames (its work between polls), so its sounds are further along. At the original's pace it
  agrees too ([Paula](#paula-every-write-in-every-frame)).
* **Load-time and work-time are not modelled**, by design: the port does instantly what takes
  the 68000 frames. Gameplay that counts loop passes *until a sound ends* (an animation that
  runs while a tune plays) can make more passes in the port; this script has none that change
  state.

Finding the first divergence: replay the log on both, `game_compare.py ORIG PORT --port` with a
dump at every poll frame (`--poll-dumps 1`, `--dump .:1:1`), take the earliest global that
differs at every lag, then the function that writes it - against the original 68000 code with
`tools/difftest.py` where it is a single function. Found this way so far: the envelope table
bound to an older compact copy in the build (sound 6 read data as a pointer), Paula raising its
start interrupt too early (the driver lost one block count), the fire bit read before the poll
frame started (a press seen one poll late), a busy-wait rule stretching loops that already
wait, and runtime cells (`_numdev`, the library bases) living outside the DATA hunk.

Recording a human playthrough: play the original in WinUAE with `game_boot.py` or the port
with `--record`; the poll-keyed log replays on the original, the build and the port. Recording
in the original is the reference: its log is the input the other two must reproduce.

## Work time: loops paced by the A500's speed

Most loops have no timer: a pass computes, draws, swaps the display buffer
(`switch_display_buffer` -> `WaitBOVP`) and polls, so the game's speed is the time the 68000
and the blitter spend drawing. The port draws in no time. It therefore counts what the game
asks for - blits and their words, sprites, mask words, characters, clears, lines - and
`port/work_time.c` charges the A500's time for it before the next wait. Poll frames do not
change, so replays and checkpoints are unaffected.

The costs come from one fit (`tools/route_timing.py --fit`, 2026-12-31): the original's frame of
every poll on eight routes against the port's counts, 12,301 passes without a delay or a file
read, spread 0.4 frames. They replace seven measured scene averages and the hundredths added to
`Delay` in the office, Money Bin and map, which were wrong as soon as a scene drew more or less
than on the day it was measured:

| What | A500 | Port with scene averages | Port with counted work |
|---|---:|---:|---:|
| mountains, a pass that scrolls a row | 79.9 | 27.4 | 78.2 |
| jungle, a pass while the camera scrolls | 15.1 | 4.6 | 14.8 |
| jungle, plain pass | 4.6 | 4.6 | 4.4 |
| caves, plain pass | 9.3 | 9.3 | 9.1 |

Whole routes, passes without a file read, port frames over original frames: 0.92 to 1.01. The
routes that took no part in the fit (the four older flights, the five random plays, the second
contest, the two keyboard routes) lie between 0.94 and 1.01, so the costs hold beyond the
passes they were fitted to. The port is still a few per cent fast. What is missing is
the computation of the 68000, which is not counted.

**Channel 0 as a clock.** The game waits for sounds with `while (audio_channel_0_stream != 0)`.
Measured from `play_sound` to the next thing the game does, on nine routes (2026-12-31): sound
0x71 (the guide's page) 182 frames on the original, 183 once, and 182 in the port, 17 times;
sound 0x21 (a change of scene) 243 in both, 35 times, once 244; the title's music ends 3,296
frames after its start in both, to the frame before or after. When a file is read between the
sound and the wait, the original waits less, because the sound plays on while it loads: sound 5
in front of the map ends after 66 frames of loading and 20 of waiting there, after 86 of
waiting in the port. So the driver and the emulated Paula keep the original's time, reloads
included. One place turns this time into state: the
idle title polls once a frame while the music plays, and the port enters that loop four
frames early, because the computing in `expand_center_bitmap_to_screen` is not counted. An
idle title therefore plays its opening four poll frames late. The next reseed, at the difficulty
choice, ends the difference.

**Not modelled: loading.** Passes that read a file take 2 to 4 times as long on the original
(WinUAE with turbo floppy). The time belongs to the drive, no rule reads it, and the port keeps
its fast loading.

Measurement note: while other workers ran on this host, text they typed reached WinUAE's
debugger console and broke runs; `commands.json` shows it.

## From compatibility port to native game

What each part of the port is for (A game logic and state, B a platform interaction the game
needs, C compatibility with a historical implementation detail, D reconstruction and
verification only), and how it leaves:

| Part | Kind | What the game gets from it | Route out |
|---|---|---|---|
| generated game C (`src/` through `port_gen.py`) | A | the game | becomes the native source module by module: a readable rewrite of one subsystem, proven equal by replay, replaces its generated units |
| the game clock in `main.c` (this change) | A | the fixed 50 Hz update the game is paced by | stays: it is the native game loop; rendering and audio can run at their own rates around it |
| `data_hunk.c` (DATA/BSS at original offsets) | C | the game indexes across separately declared globals and keeps addresses in state | typed state structures once `recovery/data_model.json` covers the indexed tables |
| `os_graphics.c` (planar bitmaps, minterm blits, copper View) | B | drawing into bitplanes, palette through copper lists | semantic draw calls (sprite with mask, rectangle copy, text, palette set) where the game's call sites show the meaning; checked by per-tick screenshot equality under replay |
| `paula.c`, translated driver (`asm_port.py`, `m68k.*`) | B + C | music and effects through a 68000 driver on emulated Paula | a native C driver once its behaviour is pinned by WAV equality per replay; the driver's state feeds back into the game only through the "sound finished" busy-waits |
| `os_exec.c` (arena, lists, ports, interrupts) | C | exec semantics the game relies on (its own MemHeader pool, interrupt servers) | goes with the code that calls it |
| `os_dos.c`, `adf.c` | B | files from the two disks | host files (the extracted assets) |
| `runtime.c` (`segload` no-op), overrides | C | overlays, Aztec startup/exit, the blitter plane union, little-endian file fields | the input poll and `seed_random` overrides are gone (2026-10-18: the recovered functions run unchanged, their hardware reads go to the emulated chips); the rest go when their callers are rewritten |
| record/replay, dumps, guest-memory checks | D | nothing | stays as the verification harness, outside the game proper |

Removed so far: the timer thread, the audio-callback interrupts and the driver lock (one
thread, a fixed order: the port became reproducible); the hand-written copies of the input poll
and `seed_random` (91 + 15 lines: the recovered functions run unchanged, with hardware reads
translated by `port_gen.py`); the port's separate definitions of runtime cells (the DATA hunk
owns them).

## Build

CMake + SDL3 3.4.16, Windows first: MinGW-w64 **i686** gcc (`C:/msys64/mingw32`) and the
SDL3 MinGW package (`C:/tools/sdl3-3.4.16-mingw/SDL3-3.4.16/i686-w64-mingw32`).
`port_gen.py` runs as a build step after `game_build.py --stage`.

## Status

2026-10-18: `tools/port_gen.py` translates all 653 C units of the Amiga build's compile
plan; 651 compile with i686 gcc without errors (two need port versions: the Aztec `_main`
startup and `_exit`, both with inline 68000 assembly; four more reach custom chips or the
CIA through raw addresses). The materialization assembly (1,450 measured BSS reservations,
symbol aliases) becomes `materialization.s`, and every DATA/BSS symbol then resolves. A
trial link leaves 133 undefined names - the platform surface:

* about 70 OS calls (exec, dos, graphics, layers, intuition, icon) and the library bases;
* the Aztec runtime pieces the game binds by name (`segload`/`freeseg` overlay loading -
  a no-op here, everything is linked - `movmem`, `index`, `argc`/`argv`, `devtab`, `errno`);
* about 50 entry points of the reconstructed assembly (audio driver, Paula interrupt
  handlers, VBlank server and callbacks) and the CODE-data tables they read;
* one unrecovered code fragment (`F_h00_4692`) and the startup/exit versions.

Later on 2026-10-18 the port links and runs (port/README.md): it boots through the
office scene with the original graphics, copper palette and text. Found the hard way:

| Amiga behaviour | What went wrong | Where it is reproduced |
|---|---|---|
| the game indexes across DATA providers (`G_h01_27E4[n]` runs into `27E8`...) | separate C globals: wrong cells, crash | `data_hunk.c`: the whole DATA/BSS hunk as one structure at original offsets |
| the game carves blocks from its own MemHeader pool and checks them on free | host-heap blocks: BAD POINTER, shutdown | exec `Allocate`/`Deallocate` on the MemHeader |
| `request_disk` walks DOSBase->dl_Root->rn_Info->di_DevInfo | NULL DOSBase: crash | `dos_init`: DosLibrary, RootNode, DosInfo, volume nodes |
| little-endian file fields are swapped in memory for the 68000 | `LoadIT() - Unknown block type` | `override/resident_F_2D66.c`, `2DBA.c`: assemble the value from bytes |
| VBlank colour cycling writes into the copper list | (would freeze the palette) | `MrgCop` builds the colour MOVEs at the layout it expects |
| a byte alias names the low byte of a big-endian `int` (`G_h01_0971` = low byte of `G_h01_0970`, the bitplane depth) | every sprite BitMap got Depth 0: no sprites, no speech bubbles | `port_gen.byte_order_aliases`: narrower views inside scalars move to the host byte |
| BltMaskBitMapRastPort indexes its minterm as source, mask, destination (0xE2 = cookie-cut) | (sprites would have been OR'd onto the background) | `F_h00_4692` in `os_graphics.c` |
| byte views of words elsewhere: 7 interior names, 4 address casts, cave cells, animation descriptors (byte-order audit above) | (would have broken the LZW decoder, the ov10 cave and the ov11 animations) | `port_gen` byte-order rules |
| the game double-buffers by swapping the View's copper list (`switch_display_buffer` sets `LOFCprList` to the list `MrgCop` built for the other bitmap) | the port showed `RasInfo->BitMap`, always the same buffer: sprites blinked, transitions showed the previous screen in the new palette (user report 2026-10-19) | `MrgCop` writes BPLCON0 and the bitplane pointers after the colour MOVEs; the display reads them back from the loaded list (`platform_planes`), and the window shows the picture taken on the game clock after the VBlank servers |
| `jg_start_animation_sequence` has no case for the kind `jg_initialize_actor_states` passes (mode 2, kind 14): a fresh actor record keeps address 0 and the 68000 reads the word at address 6 (the low word of the ExecBase pointer) | segfault on entering the jungle (user report 2026-10-19) | `override/ov11_F_41F6.c` reads through `amiga_read16`; `m68k.c` holds the reference machine's first 8 bytes (measured: ExecBase 0x00C00276, KS1.3, 512K chip + 512K slow RAM) |
| Aztec's `int` is 16 bits, so `sscanf("%d")` stores 16 bits | the host's stored 32: `jg_load_events` reads `value1` after `kind` and zeroed it, `ERROR #4555` | `runtime.c` `aztec_sscanf` (size `h` on every plain integer conversion); `port_gen` renames the game's `sscanf` |
| a loop pass that polls without waiting for time busy-waits for input: `confirm_quit_game` (Y/N), `pause_game` (P), ov07's wait for the fire button's release, the investment menu and trade screen while idle (found from the code: every loop that polls, directly or through a callee, classified by whether each pass reaches a Delay/WaitBOVP); on the A500 frames pass while it spins and the input handler delivers keys | the port takes inputs and advances time only when the game waits: Esc froze the game (user report 2026-10-19) | `port_gen` wraps each of the 52 poll calls in `POLL_PASS`; when a call site polls again with no frame passed since its last poll, that pass waits one frame (`platform_input_pass`). One poll frame per frame, as `game_boot.py` counts a busy loop on the original; passes that wait are unaffected. Both verified replays record byte-identically |

## The reconstructed assembly, translated

`tools/asm_port.py` (run by `port_gen.py`) translates the RECONSTRUCTED_ASM modules - the
audio driver, the four Paula interrupt handlers, the VBlank server and its colour
callbacks - and the TYPED_CODE_DATA tables (scores, envelopes, selectors) mechanically, so
the port plays the reconstructed driver itself rather than a rewrite of it:

* every instruction becomes one labelled C statement on the register file of
  `port/m68k.h`, with the condition codes the following branch reads;
* original addresses come from instruction sizes and the assembler's span-dependent
  branch sizes, plus two Manx rules found in the build's bytes: a `public` declared
  outside `dseg` is addressed `d16(a4)`, and `jsr label` assembles PC-relative. Every
  address-named label and every label in `build/game/DuckTales.sym` (700) is checked
  against the computed layout;
* a code address is `M68K_CODE_BASE` + its original offset. The DATA hunk's jump tables
  (`recon_h00_544C + 200`) and the Interrupt structures hold these keys and
  `m68k_run()` dispatches them; the five entries the C code calls get C wrappers that
  push their arguments as Aztec C does;
* memory is host-order (the DATA hunk and heap hold what the C code wrote), except the
  tables, which keep their big-endian bytes (32-bit references patched in at start), and
  0xDFF000-0xDFF1FF, the custom chips (`port/paula.c`);
* the driver's entries from the game, the VBlank server, Paula's block interrupts and the input
  handler come one after another on the run's clock, as on one CPU.

Paula starts with DMA and interrupts master-enabled, as the OS leaves them; the driver
never sets those bits itself. With the driver running, the title screen stays until its
tune ends (about 66 seconds) before the office scene, as on the Amiga; the silent stub
had skipped that wait.

The writes of the translated driver are compared with the original's ([Paula](#paula-every-write-in-every-frame)).
