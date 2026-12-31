# DuckTales versions, symbols and naming evidence

Surveyed 2026-12-12 at `53b92b1`, extended 2026-12-21 with raw floppy images, sister
games and unused disk space. This is a research note. The fixture lock and
the acceptance ledger remain authoritative.

## Which version are we matching?

**Keep the locked Amiga specimen as the exact target. Use [SPS 0299](https://www.softpres.org/?gameid=299&id=%3Agames)
as a separate retail reference.** Both European disk sets were inspected. The
locked executable differs from the retail reference in two bytes in one
function. The [WHDLoad 1.1 release](https://www.whdload.de/games/DuckTales.html)
dates the installer update, so it tells us nothing about a game v1.1.

The supplied filenames say 1989. I computed CRC32 over each complete 901,120-byte
ADF and compared the values to independently published listings.

| Disk | CRC32 | Catalogue entry |
|---|---|---|
| DT1 | `b803b554` | [v1.0 (1990) disk 1, marked **[cr]**](https://www.planetemu.net/en/rom/commodore-amiga-games-adf/duck-tales-the-quest-for-gold-v1-0-1990-titus-disk-1-of-2-cr) |
| DT2 | `9d64f904` | [v1.0 (1990) disk 2](https://www.planetemu.net/en/rom/commodore-amiga-games-adf/duck-tales-the-quest-for-gold-v1-0-1990-titus-disk-2-of-2) |

### Retail comparison

The [No-Intro catalogue](https://minerva-archive.org/assets/dats/No-Intro/Commodore%20-%20Amiga%20%2820240604-172503%29.dat)
labels the plain Europe set **0299** and the one with “(0299) (Alt)” in the
filename **x004**. The four IPFs from the [preservation collection](https://archive.org/details/myrientarchive-commodore-amiga)
match the catalogue SHA-1s below. Inspecting the actual images matters here.

| Set | Disk 1 SHA-1 | Disk 2 SHA-1 |
|---|---|---|
| 0299 | `f4edd6fa6b57ebb86a5fcc0ce1a4847a1576d5d3` | `bb3b8b6999990ee30df5164e0c62d54f694db961` |
| x004 | `2c3f026022fb44903ba9c96338dde39a559656fb` | `fde0151953f7416c2ceae9963388a5fa8a64e693` |

For each image I checked the [IPF](https://www.kryoflux.com/download/ipf_documentation_v1.6.pdf)
track data CRCs for 160 logical tracks, decoded the Amiga odd/even sector
fields, required all 1,760 unique sectors and ran the resulting volume through
`tools/ofs.py`. The two sets have identical logical sectors on both disks
(CRC32 `d778051d`, `b950970b`). This comparison excludes physical track timing
and extra tracks. These are one executable reference.

* Retail `DT1:DuckTales` is 193,004 bytes, SHA-256
  `fc8d53c4345e5965e5b9db4e2c31f29e7f2af1d81b6145c8bedf3292d418dc30`.
  A full byte comparison and `tools/hunk.py` put **both** differences in
  [ov13_F_0942](../src/recovered/complete-c/ov13_F_0942.c), the office security
  challenge. The locked copy skips the alert and returns success regardless
  of the choice. The retail copy distinguishes the outcomes. This was a
  static inspection. All other hunks, relocations, descriptors and callers
  agree. Neither executable contains development symbols.
* Case-folded OFS paths pair all 39 files. All 17 game containers and all
  12 DT2 files agree. Other differences on DT1 are `readme`, `info`, their
  Workbench icons and `.info`. The extra text includes installation guidance.
* The exact proof for the challenge applies to the locked specimen only.
  Keep the lock intact. A future retail behavior test should isolate the
  challenge and both outcomes before making any change to the port.

Eleven distinct local ADF CRCs were checked separately. Two complete DT1
volumes (`62c2c81b`, `af582f7c`) carry the same third executable, SHA-256
`f22909252e24cea32d814be6d2929f6309ed19024d2905041378865183ce97c6`,
seven bytes different from the lock, all in ov13. Three damaged volumes
yielded the same executable from a readable file chain. A fourth failed
that check too. Four readable DT2 volumes have identical game resources.
Counting disk labels as independent program versions would overstate the evidence.

## What survives locally

* **Amiga.** Both ADF SHA-256 values and all 39 extracted file hashes agree with
  [the lock](../evidence/fixture-lock.json). `DT1:DuckTales` is 193,004 bytes,
  SHA-256 `00ad5a2860110701d5fe2acd6834d0a9c819d6659a8af9bdbc1a9e1a99aea481`.
  [The parser accounts for every byte](../evidence/executable/hunks.json).
  There are no UNIT, NAME, EXT, SYMBOL or DEBUG records and no separate source,
  map, symbol or object files in the OFS directory listings. The diagnostics preserve four original function names, which are
  [bound to their entry points below](#original-names-in-the-diagnostics).
* **DOS.** All 18 files under `assets/dos` compare byte for byte with the
  sibling `D:/Prog/dostales_recon/assets`. These are one DOS reference, and its
  executable is [a patched copy](#the-local-dos-executable-is-patched).
  `DUCKTALE.EXE` is 165,218 bytes, SHA-256
  `f5454d4e3b760aede974f6e08f0b441ba5ebae556205ca86e99816da088381a9`.
  The sibling's `evidence/exepack-overlays.md` describes the packed root and
  ten overlays. Its `evidence/string-fingerprints.json` independently records
  `AllocBM`, `LoadIT`, `malloc_threshold` and `ITALLOC.ASM`. The latter two
  are DOS evidence only. No sidecar symbols were present. A raw scan of the EXE
  and IT.DRV found no NB00/02/05/08/09/11 tags. This is a limited check of
  the distributed bytes, including packed data.
* **Shared assets.** Using `tools/ofs.py`, comparing same-named archives by
  full file content yielded six identical pairs. `CAVEMAPS`, `CHART`, `CLUES`,
  `INVEST`, `LOC` and `LOOT` have 8, 5, 16, 15, 35 and 37 entries respectively.
  A DOS consumer of the same record can help interpret an unknown field.
  Compare the field offset and use on both machines. Avoid transferring record
  numbers blindly. For example, `MAIN.ARC` has 42 Amiga entries and 43 DOS
  entries, and `JG.ARC` has 23 and 20.

## Original names in the diagnostics

These four are the original programmers' names, unlike the rest of
[names.json](../recovery/names.json). Each is bound by the code that raises the
message, not by the spelling alone. [report_loader_error](../src/recovered/resident/resident_F_3674.c)
maps the error codes to text.

| Name | Function | Binding |
|---|---|---|
| `LoadIT` | [291E](../src/recovered/resident/resident_F_291E.c) | Raises the 2000 range ("LoadIT() - BitMap AllocBM failed") and, from the record-kind default, the 5000 range ("LoadIT() - Unknown block type") |
| `AllocBM` | [3B16](../src/recovered/resident/resident_F_3B16.c) | The call whose zero result raises the 2000 range in `LoadIT` |
| `AllocPlane` | [3A6E](../src/recovered/resident/resident_F_3A6E.c) | The only place that raises 6000 ("AllocPlane() -  AllocMem() failed"), when its allocation fails |
| `InitAV` | [ov04 1E36](../src/recovered/ov04/ov04_F_1E36.c) | Prefixes all five of its failure messages. The cleanup function 27FE reuses one of them |

`LoadIT` also reports "Can't allocate TSTRUCT", the original name of its text block
structure. The struct tag in `src/` is unchanged.

## Raw floppies and sister games

On 2026-12-21 eight Archive.org files were downloaded, checked against the listed
SHA-1 values and scanned without running them. The scan covered directory entries,
deleted entries, free clusters, the unused end of every file, CodeView and Turbo
Debugger tags, and underscore-prefixed identifiers. **None contains a symbol table.**

| Item | Result |
|---|---|
| DuckTales DOS: [001147](https://archive.org/details/001147-DuckTalesTheQuestForGold), [720K](https://archive.org/details/disneys-ducktales-the-quest-for-gold-1990-720k), [img](https://archive.org/details/duck-tales-quest-for-gold-disney-1990), [kfx 360K and 720K](https://archive.org/details/disneys-duck-tales-the-quest-for-gold-1990-walt-disney-computer-software-inc.-kfx) | Two masters. 360K: SHA-256 `eb044d34…` and `8ab4fb77…`. 720K: `654d3d4f…`. No deleted entries and uniform free space. File ends hold only readme text, directory entries of the game files and binary data |
| [Harley-Davidson: The Road to Sturgis](https://archive.org/details/001736-HarleyDavidsonTheRoadToSturgis), DOS | File ends hold about four lines of C that call `tty_b`, and directory remains from the development machine (`ENGINE.C`, `INIT.C`, `DATA_DEF.H`, `HG.MAP`, `HG.LNK`). Only the listings survive. `HG.EXE` shares the `AllocBM`, `AllocPlane`, `InitAV` and `LoadIT` messages and names `MEMORY.ASM` where DuckTales names `ITALLOC.ASM` |
| [Grave Yardage](https://archive.org/details/grave-yardage-acitivision-1989), DOS | One deleted installer and remains of a game executable's text. Nothing that names a function |
| [The Three Stooges](https://archive.org/details/msdos_The_Three_Stooges_1987), DOS | `STOOGES.EXE` has `AllocBM`, `get_group`, `InitVideo` and `InitAudio` messages. It is EXEPACKed and was scanned packed. The item is a repackaged file set, so unused disk space could not be checked |

`tty_b(buffer, text, number, number, number)` does not fit `draw_text`, and nothing
links it to a DuckTales function. It was not imported. The locked Amiga disks have
11 and 255 unallocated sectors. Those sectors hold fill patterns and readme text. The file ends add
remains of system files and directory entries. Neither names a function.

### The local DOS executable is patched

All five floppy images carry the same `DUCKTALE.EXE`, 165,218 bytes, SHA-256
`41c4b00cd68e703f63aadbc02dbdb477ea902cf338d1d071d0d2feb9a7ae0497`. The copy in
`assets/dos` differs in two bytes at file offset `0x1090F`: `or ax,ax` (`0B C0`)
became `or bp,bp` (`09 ED`) after a far call, so the following `jne` no longer
tests the result. This has the shape of a protection bypass. The called function
was not traced. `dostales_recon` locks the patched copy. The other DOS game
files are identical. The local `README.TXT` is not on the floppies.

## External leads checked against this tree

OMKR publishes [Amiga recompiler notes](https://github.com/OMKR/DuckTales-The-Quest-for-Gold-Amiga-Recompilation/blob/d6e1b8f96e52f2884bc7ecd1a2a75715ec0443ba/NOTES.md#L147)
and [DOS notes with Amiga sound research](https://github.com/OMKR/DuckTales-The-Quest-for-Gold-Dos-Recompilation/blob/9f45e7cd7cee02270b7ff43adc5faa57ada09a04/NOTES.md#L553).
The program sizes and several addresses agree. No matching executable hash was
established. These are modern interpretations. The following observations have
local support and can guide a naming pass through `recovery/names.json`.

| Area | Local evidence and limits |
|---|---|
| Sample archive handles | [50E8](../src/recovered/resident/resident_F_50E8.c) opens `dt1.as` into `A7CE`. [0FDE](../src/recovered/resident/resident_F_0FDE.c) opens `dt2.as` into `A7D2`. [53E6](../src/recovered/resident/resident_F_53E6.c) closes both. |
| Sample setup | [4AF0](../src/recovered/resident/resident_F_4AF0.c) constructs waveforms and noise. [48D4](../src/recovered/resident/resident_F_48D4.c) derives five additional 256-byte waveforms by stepping through the first at powers of two. [49A0](../src/recovered/resident/resident_F_49A0.c) reads DT1 records 11–17 into slots 48–54 and sends records 18–19 to [46CE](../src/recovered/resident/resident_F_46CE.c), which builds three sample variants. The disk headers independently give kind 3 for 11–17 and kind 6 for 18–19. |
| Scene audio | [4D04](../src/recovered/resident/resident_F_4D04.c) selects the archive through `2042`, walks a list from `1F9E` to a terminator, stores loaded blocks at `B206` and records the set in `B1F0`. [4EC6](../src/recovered/resident/resident_F_4EC6.c) frees the blocks and resets the set to −1. |
| Sound waits | [Relocation](../evidence/executable/relocations.json) H1+29FA points at H1+2A12. [57E4](../src/recovered/asm-reconstructed/resident_driver_57E4.asm) installs a stream address at channel offset +4. [5A50](../src/recovered/asm-reconstructed/resident_driver_5A50.asm) advances it. The game tests the channel-zero stream at H1+2A16 for completion. It aliases the record. |
| Scene palettes | The [external palette list](https://github.com/OMKR/DuckTales-The-Quest-for-Gold-Dos-Recompilation/blob/9f45e7cd7cee02270b7ff43adc5faa57ada09a04/runtime/amiga86.c#L330) uses file offsets. Subtract H1's file offset `0x9C40`. Established controls are the plane at `15A6` and wealth comparison at `1566`. Local fade calls support mountains `15E6`, photography `1626`, caves `16A6`, jungle `16E6` and Money Bin `18E6`. [Photography](../src/recovered/ov09/ov09_F_0000.c#L611) briefly installs `1666` then fades back to `1626`. In the fixture only indices 1–7 and 16–29 are white in that flash palette. |

One useful disagreement concerns the [external picture overrides](https://github.com/OMKR/DuckTales-The-Quest-for-Gold-Dos-Recompilation/blob/9f45e7cd7cee02270b7ff43adc5faa57ada09a04/runtime/amiga86.c#L344).
They give MAIN records 36 and 37 the same palette. Our [screen selector](../src/recovered/resident/resident_F_0640.c)
uses different tables at `1966` and `19A6` and their bytes differ. Preserve that distinction.

## Two verification findings

* The question about missing selector entries in [the audio chapter](game/audio-and-input.md)
  predates the full selector. On the locked executable, slots 126 and 127
  relocate to H0+64C0 and H0+64C5. The [scores](../src/recovered/code-data/audio3_04.asm#L347)
  supply 0 and 1 respectively to command 0x9F. H1+29AA routes it to
  [5DBC](../src/recovered/asm-reconstructed/resident_driver_5D92.asm#L41), which writes
  `audio_volume_output_enabled`. In a strict headless port run with seed 0x8000,
  raw S presses at polls 50, 100, 150 and releases one poll later issued
  127, 126, 127. The enable byte began at 1 and read 1, 0, 1 on polls
  51, 101, 151. This tests the enable byte, without establishing audio output parity.
* On this host the existing SDL3 executable recorded and replayed 6,000 idle
  ticks in strict headless mode. The event logs, 149 checkpoint index entries
  (poll 1 then every 25), and screenshots at ticks 1,000 and 5,000 agreed.
  Raw state dumps differed. Every differing byte in the checked pair lay in
  a 32-bit value that shifted by the observed DATA base delta. Eight big-endian
  fields in H1 also appear in the relocation ledger. A constant delta is a
  diagnostic. Verify pointers by region and target before claiming equality.
  This run did not compare the port with WinUAE.

## Search coverage and remaining leads

On 2026-12-12, GitHub repository search for `DuckTales Quest Gold` located the
two OMKR projects. Web searches for the title with source code, debug symbols,
prototype, decompilation, Incredible Technologies and programmer names did not
locate original development material. Searches of indexed Archive.org, DiscMaster
and gamehistory.org pages, the Amiga executable hashes, the LoadIT diagnostics
and `ITALLOC.ASM` produced no verified symbol-bearing build. These searches
do not establish absence from unindexed collections.

### Atari ST

The [Atari ST release](https://www.atarimania.com/games/atari-st-games-duck-tales-the-quest-for-gold-43506)
has useful resource labels. Two modified ST disks ([Empire](https://archive.org/details/Duck_Tales_The_Quest_for_Gold_1990_Disney_Software_en-fr_cr_Empire_t)
and [alternate](https://archive.org/details/Duck_Tales_The_Quest_for_Gold_1990_Disney_Software_en-fr_cr_Empire_t_a2))
contain 94 identical files after FAT12 extraction. The only program header
found in those files belongs to `AUTO/CARLODUK.PRG` (78,638 bytes, SHA-256
`4f832362ddbbdc80a9050b73c7a4e81d9af6bd0110141d2353c5b7eb13fd17fa`).
Its symbol length is zero, as are the lengths in `RUNME.TOS` and `FILES/DTLA`
from the [hard-drive adaptation](https://archive.org/details/atarist-hd-gemdos-gemdrive-ducktals).
No sidecar debug files were found. Packed content could still hold more.
No external executable was run.

The six English/French ASC files decoded to the lengths at bytes 2–5
(little endian) with LSB-first LZW from byte 7, initial width 9, first
dictionary entry 257 and width increases at powers of two. Comparing the
decoded English data against the output of `formats/decode.py` found
37/37 Amiga treasure names in order in `ANGTRESO.ASC`, 34/35 location names in
order in `ANGLOC.ASC` (exception at zero-based index 15) and 16/16 opening
clue lines in `ANGCASTO.ASC` in a different order. These are string searches.
Use text to align records before comparing consumers. The archive formats and
indices cannot be assumed interchangeable. No ST name was imported into
`src/` solely on this evidence. The C64 release remains unexamined.
