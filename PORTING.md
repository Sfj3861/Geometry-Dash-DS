# Porting Geometry Dash Advance to Nintendo DS

This branch is the Nintendo DS porting workspace. The upstream reference is
[Geometry Dash Advance](https://github.com/AleFunky/geometry_dash_advance), supplied
as the 0.9 beta source archive.

## Source audit

The supplied archive identifies itself as a Game Boy Advance demake. Its
`Makefile` targets the GBA (ARM7TDMI), links `libgba`, `libtonc`, and `mm`,
and uses GBA-specific graphics, input, memory, and save routines. Those parts
must not be copied unchanged into a Nintendo DS build.

The upstream project is written primarily in C and its build file includes
`audio/*.xm`, `audio/*.s3m`, and `audio/Sfx/*.wav` through Maxmod's
`mmutil` tool. This is a useful audio-pipeline reference, but the DS port
must use the Nintendo DS Maxmod/libnds integration and be tested separately.

## Porting rules

1. Keep this repository's Nintendo DS target and its devkitPro/libnds build.
2. Port gameplay systems in small, testable units; replace GBA-specific APIs
   with libnds equivalents rather than carrying over GBA registers or libraries.
3. Preserve upstream copyright and license notices in files derived from
   Geometry Dash Advance. See `LICENSE-GDA-MIT`.
4. Treat art, music, samples, fonts, and level data as separate assets. The
   MIT code license does not automatically grant rights to every third-party
   asset listed in the upstream archive. Replace assets unless their
   individual permissions are verified.
5. Keep attribution and a per-asset license/credit record.

## Port milestones

- [x] Create an isolated porting branch.
- [x] Record the upstream architecture and licensing boundaries.
- [ ] Replace the prototype's monolithic gameplay loop with portable gameplay modules.
- [ ] Port player physics and collision to libnds.
- [ ] Integrate the DS Maxmod soundbank pipeline for XM music and WAV effects.
- [ ] Port menus, level loading, and save handling.
- [ ] Build and test the ROM in an emulator, then on hardware.

## Current status

No upstream gameplay source or third-party assets have been imported yet. The
existing DS prototype remains intact on this branch while the port structure
is prepared.
