# MONOMOON — Native PSP Port

This repository tracks the source-driven reconstruction of MONOMOON as a native PSP application. The target is original PSP hardware and PPSSPP.

## Current milestone

**Bootstrap/toolchain milestone — not a playable port.** The supplied PSPDev toolchain (GCC 15.2.0) successfully compiled and packaged a native PSP EBOOT. The bootstrap currently displays a diagnostic screen and exits on Cross.

## Recovered source package

The uploaded game files were inspected and the PCK payload was extracted successfully:

- 11,245 files recovered
- 290.94 MB extracted
- 0 extraction failures and 0 MD5 mismatches
- 740 Godot scene resources (`.scn`)
- 610 compiled scripts (`.gdc`)
- 3,447 texture resources (`.ctex`)
- 341 audio resources (`.oggvorbisstr`)
- 39 shaders and 16 translation resources

The source archive and original APK/EXE/PCK are not committed here yet: the PCK and APK exceed GitHub's regular 100 MB per-file limit, and this repository workflow does not currently have an LFS binary-upload path. The files must not be represented as backed up to this repository until an actual binary upload is verified. Keep the original uploads available until a durable archive location is confirmed.

## Repository layout

- `bootstrap/` — native PSP bootstrap source and build recipe
- `docs/BUILD_STATUS.md` — verified build and port status
- `docs/SOURCE_INVENTORY.md` — recovered resource inventory and retention note

## Build

With PSPSDK installed and `PSPDEV` / `PSPSDK` configured:

```sh
cd bootstrap
make clean
make
```

The build produces `EBOOT.PBP`.

## Important limitations

- The bootstrap is not a game demo and contains no playable MONOMOON gameplay.
- Godot `.gdc` scripts still require bytecode analysis/reconstruction.
- Godot `.scn` and `.ctex` resources need conversion for a native PSP engine.
- No PPSSPP or physical PSP runtime test has yet been recorded.
- Do not report a complete port until the full game, assets, controls, audio, saves, and campaign have been implemented and tested.
