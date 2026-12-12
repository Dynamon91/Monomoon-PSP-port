# Build and port status

## Verified completed work
- Recovered 11,245 PCK resources (290,942,091 bytes) with 0 extraction failures and 0 MD5 mismatches.
- Identified Godot 4.6.0 project metadata and the startup scene path.
- Decompressed all 610 GDSC v101 script containers (6,786,280 payload bytes; 0 failures).
- Reconstructed readable GDScript token streams for all 610 scripts with a local v101 parser (0 parser failures). Comments/original formatting are not retained; reconstructed scripts have not yet been executed in Godot.
- Recovered player movement/input defaults and documented them in `docs/PLAYER_MOVEMENT_ANALYSIS.md`.
- Implemented a native C player-kinematics subset.
- Passed 8 host-side movement tests.
- Built a native PSP EBOOT with PSPDev GCC 15.2.0. It includes the motion module and a controller-driven physics test harness.
- Verified EBOOT structure with `unpack-pbp`; DATA.PSP is 139,836 bytes.

## Overall completion estimate
**4%** — rough engineering estimate, not a measured percentage of playable content. Source recovery and the first motion subsystem are underway; no original game scene is playable yet.

## Not completed
- Current EBOOT is a physics test harness, not a playable MONOMOON level.
- No PPSSPP or physical PSP runtime test has been recorded.
- Scene graphs, collisions, tile maps, platforms, room transitions, and gameplay object behavior are not reconstructed for PSP.
- 3,447 textures, 341 audio resources, and 39 shaders still require conversion/validation.
- Native rendering, resource streaming, audio, save data, menus, cinematics, and the full campaign remain outstanding.
- The basic motion module does not include slope physics, rolling, sliding, climbing, swimming, crush behavior, platform interactions, or animation/audio events.

## Next engineering tasks
1. Parse serialized Godot scene/resource data and build the startup-scene dependency graph.
2. Reconstruct collision and platform behavior around the recovered movement controller.
3. Convert representative original textures and audio to PSP-compatible formats.
4. Build the PSP GU renderer and resource/room loading pipeline.
5. Integrate actual MONOMOON scene content and gameplay systems; avoid placeholder levels.
6. Test in PPSSPP and on hardware when available.

## Source retention
The 14 large binary upload parts are being uploaded by the user to GitHub Releases. Until the Release assets are present and checksum-verified, this repository is not a complete backup of the original APK, EXE, PCK, PSPDev archive, or recovered-resource archive.
