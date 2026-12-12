# MONOMOON — Native PSP Port

This repository tracks a source-driven reconstruction of MONOMOON as a native PSP application targeting original PSP hardware and PPSSPP.

## Current milestone

**Native player-motion harness — not a playable port.** The supplied PSPDev GCC 15.2.0 toolchain builds an EBOOT containing the first source-derived player kinematics module. Eight host-side tests pass. The PSP EBOOT exposes analog/D-pad movement and Cross jump in a diagnostic physics harness; it does not yet load an original game scene.

## Recovered source package

- 11,245 PCK resources extracted (290,942,091 bytes)
- 0 extraction failures and 0 MD5 mismatches
- 740 Godot scene resources
- 610 compiled GDScript resources
- 3,447 texture resources
- 341 audio resources
- 39 shaders and 16 translation resources

All 610 GDSC v101 scripts have been decompressed and reconstructed into readable token streams locally. This restores code tokens but not comments or original formatting, and the reconstructed scripts have not yet been validated by executing them in Godot.

## Repository layout

- `bootstrap/` — PSPSDK build, player motion module, and host tests
- `tools/` — source-container extraction and GDSC tools
- `docs/BUILD_STATUS.md` — verified status and remaining work
- `docs/PLAYER_MOVEMENT_ANALYSIS.md` — source-derived movement specification
- `docs/SOURCE_INVENTORY.md` — recovered resource inventory

## Build

With PSPSDK installed and `PSPDEV` / `PSPSDK` configured:

```sh
cd bootstrap
make clean
make
```

The build produces `EBOOT.PBP`.

Host regression tests:

```sh
cd bootstrap
gcc -std=c99 -Wall -Wextra -Werror -Iport/gameplay port/gameplay/player_motion.c tests/test_player_motion.c -lm -o tests/test_player_motion
tests/test_player_motion
```

## Important limitations

- The current EBOOT is a physics test harness, not a playable MONOMOON level.
- No PPSSPP or physical PSP runtime test has been recorded.
- Scene graphs, collision geometry, tile maps, platforms, menus, audio, saves, and campaign content still need conversion/reimplementation.
- Godot textures, audio, shaders, and serialized scenes need PSP-compatible conversion.
- Do not report a complete port until the full game, assets, controls, audio, saves, and campaign have been implemented and tested.

## Large source archive

The original APK, EXE, PCK, PSPDev archive, and recovered resources are being split for GitHub Release upload. The 14 binary parts are not considered backed up until uploaded and checksum-verified.
