# Geometry Dash Advance → Nintendo DS

This branch is the DS porting workspace. The supplied Geometry Dash Advance
0.9 beta archive is a GBA project: its original build targets GBA hardware and
uses GBA-specific libraries and APIs. Its gameplay code is a reference, not a
drop-in Nintendo DS source tree.

## Porting rules
- Keep the Nintendo DS target on devkitPro, devkitARM and libnds.
- Port gameplay systems incrementally; replace GBA-specific calls with DS APIs.
- Preserve upstream MIT notices for source actually derived from upstream.
- Treat graphics, music, samples, fonts and level data as separate assets.
  The code license does not automatically clear third-party assets.

## Current DS implementation
- `include/player.h`, `source/player.cpp`: player state, gravity and jump.
- `include/level.h`, `source/level.cpp`: test-level obstacle definitions.
- `source/main.cpp`: DS input, bitmap rendering, scrolling and collisions.

These are newly written DS-side modules using the same general game concepts;
the upstream GBA source has not yet been imported.

## Build
The GitHub Actions workflow builds the `GeometryDashDS.nds` ROM on pushes,
pull requests and manual workflow dispatch. The ROM is published as the
`GeometryDashDS-nds` workflow artifact when the build succeeds.

## Next milestones
- [x] Isolated porting branch and licensing boundaries.
- [x] Modular player physics and test-level data.
- [ ] Build with devkitPro/libnds and resolve compiler/linker issues.
- [ ] Test collision edge cases and frame pacing.
- [ ] Integrate Nintendo DS Maxmod and a cleared XM test module.
- [ ] Port more game modes, level loading, menus and save handling.
