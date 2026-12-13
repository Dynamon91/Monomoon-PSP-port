# Build and port status — MONOMOON native PSP port

## Verified completed work
- Recovered 11,245 PCK resources (290,942,091 bytes) with 0 extraction failures and 0 MD5 mismatches.
- Identified Godot 4.6.0 project metadata and the startup scene path.
- Decompressed all 610 GDSC v101 script containers (6,786,280 payload bytes; 0 failures).
- Reconstructed readable GDScript token streams for all 610 scripts locally with the v101 parser (0 parser failures). Comments and original whitespace are not retained; reconstructed scripts have not been runtime-validated in Godot.
- Recovered player movement/input defaults and documented them in `docs/PLAYER_MOVEMENT_ANALYSIS.md`.
- Implemented native C player kinematics: acceleration, state speed caps, ground/air friction, gravity, fall cap, buffered jump, coyote time, and one additional air jump. Added a 60 Hz fixed-step simulation driver that combines kinematics with static and slope collision, caps catch-up work at five steps per rendered frame, and counts discarded backlog steps.
- Implemented portable swept-AABB collision against static rectangles, with contact flags, tangential sliding, minimum-translation-vector recovery for initial overlaps, and upward-slope landing/tangential-velocity resolution. Added a combined movement API that runs the static sweep and then resolves slope contacts using the pre-move position; an integration regression test is now in CI.
- Previously executed host tests: 8 player-motion tests and 3 collision tests passed. Two additional collision regression cases for initial-overlap recovery have been added; they are awaiting execution in the newly added GitHub Actions workflow.
- The PSP Makefile links the motion, static-collision, slope-collision, and fixed-step simulation modules. A previous EBOOT build was structurally verified with `unpack-pbp`; this exact latest source revision has not been rebuilt in this environment. GitHub Actions now compiles and runs player-motion, static-collision, dynamic-push, and slope-collision host tests on pushes and pull requests.

## Current overall completion estimate
**5%** — rough engineering estimate, not a measured percentage of playable content. This reflects source recovery and early native subsystems only; no original game scene is playable.

## Not completed / limitations
- The EBOOT remains a controller-driven physics test harness, not a playable MONOMOON level.
- No PPSSPP or physical PSP runtime test has been recorded.
- Static collision currently supports axis-aligned rectangles. The combined static-plus-slope movement API is now called by the fixed-step simulation module, and the PSP debug harness now calls that simulation module in a simple test arena with static floor/walls and an upward ramp. This is still a physics harness, not a reconstructed level, and the PSP-target binary has not been rebuilt or emulator-tested for this revision. The dynamic-push prototype propagates a body chain along its dominant axis and transactionally rejects a chain if any body would overlap a static rectangle; it does not yet slide a blocked chain around geometry or reproduce the original ShapeCast2D/push-queue rules. Moving platforms and room activation are not yet ported.
- Full player states (rolling, sliding, climbing, swimming, launchers, crush handling), animation events, and gameplay object behavior remain outstanding.
- Scene graphs, tile maps, room transitions, and original level/campaign reconstruction remain outstanding.
- The 3,447 texture resources, 341 audio resources, and 39 shaders still require conversion/validation.
- Native rendering, resource streaming, audio, save data, menus, cinematics, and full campaign remain outstanding.

## Next engineering tasks
1. Integrate and validate slope contacts in the fixed-step movement update, then replace the dominant-axis push prototype with the source-faithful object-push queue.
2. Parse serialized Godot scene/resource data and build the startup-scene dependency graph.
3. Convert representative original textures and audio to PSP-compatible formats.
4. Build the PSP GU renderer and resource/room loading pipeline.
5. Integrate actual MONOMOON scene content and gameplay systems; avoid placeholder levels.
6. Run the EBOOT in PPSSPP and on hardware when a test environment is available.

## Source retention
The 14 large binary upload parts were being uploaded by the user to GitHub Releases. Until the Release assets are present and checksum-verified, the repository must not be treated as a complete backup of the original APK, EXE, PCK, PSPDev archive, or recovered-resource archive.


## Latest verified CI
- Workflow run 49006173855 completed successfully: player-motion and static-collision tests passed.
- Workflow run 49006505656 completed successfully: player-motion, static-collision, and the initial three dynamic-push tests passed.
- The improved transactional push implementation adds wall-blocked rollback and invalid-input cases (five dynamic-push tests total). Workflow run 49012840656 completed successfully; player-motion, static-collision, and dynamic-push jobs all passed.
- Slope collision is a separate prototype with three host regression cases. The first CI attempt failed because one test expected the wrong tangent direction; the test was corrected and workflow run 49013522334 passed all four test groups (player motion, static collision, dynamic push, and slope collision). Current implementation remains a gameplay-physics foundation; no reconstructed MONOMOON room or complete playable PSP game is verified yet.

- Latest integration commit `a58e01b0cc1691a5835d6a0bb294725d72d3c2e8` adds a public combined movement API (`mm_collision_move_with_slopes`) and a fourth slope regression covering movement through the static sweep into a ramp. Workflow run 49014367459 was triggered; its result must be checked before calling this integration test verified.

- Added `player_simulation.c/.h`: 60 Hz accumulator, bounded five-step catch-up, motion/collision synchronization, and jump edge handling. Added host tests for two-step advancement, equal results at 30 Hz versus 60 Hz render cadence, and catch-up backlog capping. Added resting-contact detection to retain floor/wall grounding across stationary ticks. Workflow run 49047761869 passed all five host suites, including the new fixed-step simulation tests. The latest harness update triggered run 49047792491, which also passed all five host suites.

- The PSP debug harness now samples elapsed microseconds and feeds rendered-frame delta into the fixed-step simulation API. It uses a small collision test arena with static floor/walls and an upward line ramp; this is only a physics test arena and does not contain extracted MONOMOON art or level content. The latest source revision has host CI coverage, but the PSP toolchain build and PPSSPP/hardware runtime remain unverified.
