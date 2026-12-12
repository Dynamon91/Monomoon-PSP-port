# Build and port status

## Verified completed work

- Recovered 11,245 files from the uploaded Godot PCK.
- Extracted 290.94 MB with 0 extraction failures and 0 MD5 mismatches.
- Identified major resource counts: 740 scenes, 610 compiled scripts, 3,447 textures, 341 audio resources, 39 shaders, 16 translations.
- Installed the supplied PSPDev toolchain; PSP GCC 15.2.0 and packaging utilities were available.
- Compiled and linked a native PSP user-mode ELF.
- Packaged an EBOOT.PBP and verified its structure with `unpack-pbp`; DATA.PSP payload was 137,196 bytes.
- Added the bootstrap source and build recipe to this repository.

## Current project completion

**3% (engineering bootstrap / source recovery only; rough planning estimate, not a measured gameplay-completion metric).**

## Not completed

- No playable MONOMOON gameplay has been ported.
- The bootstrap is only a diagnostic screen.
- No PPSSPP or physical PSP runtime test has been recorded.
- Godot compiled scripts, scenes, textures, and audio still need reverse engineering/conversion.
- Native renderer, gameplay, input mapping, audio, streaming, save data, menus, and complete campaign remain to be implemented.

## Next engineering tasks

1. Resolve the real startup scene and dependency graph from project metadata and UID cache.
2. Analyze compiled script bytecode and scene structures.
3. Convert textures/audio into PSP-compatible formats.
4. Implement a native PSP renderer, resource streaming, input, audio, and save system.
5. Reconstruct and verify the complete game, not just a vertical slice.
6. Test each milestone in PPSSPP and, where possible, real PSP hardware.

## Source retention warning

The original APK, Windows EXE, PCK, PSPDev archive, and full extracted resource archive are not all stored in this Git repository. The large APK/PCK and recovered resource archive exceed GitHub's standard per-file upload limit. Do not delete the originals or assume they can be recovered from this repo until a separate durable archive upload has been verified.
