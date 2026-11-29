# Geometry Dash DS — prototype 0.1

First Nintendo DS homebrew prototype: green cube, ground, red spikes, blue blocks, gravity, jump and basic collisions.

## Build
Install devkitPro with the Nintendo DS development tools (devkitARM/libnds), then:

```sh
make
```

The output is `GeometryDashDS.nds`.

GitHub Actions also builds the ROM and uploads it as an artifact for each push.

## Controls
- **A / B / X / Y / L / R / Up**: jump
- **START**: restart

This is an early prototype; not yet the planned 1.0. Tested-on-hardware status is not claimed.
