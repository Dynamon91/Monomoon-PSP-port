# MONOMOON player movement — recovered source specification

Source basis: locally reconstructed `gg/scripts/game/player/movement_controller.gdc` and `gg/scripts/game/player/input_model.gdc` from the supplied Godot export. These values are source-derived. Compiled token streams do not retain comments or original whitespace.

## Input model
- Horizontal and vertical axes use a **0.4 deadzone**.
- Horizontal movement input resolves to -1, 0, or +1 after the deadzone.
- Vector input is normalized only when length squared exceeds 1.
- Jump buffering is **0.1 seconds / 100 ms**.
- Up can be mapped to jump when the `up_is_jump` setting is enabled.
- Dizzy movement reverses horizontal direction.

## Recovered movement defaults

| Parameter | Value |
|---|---:|
| Ground acceleration | 1800 px/s² |
| Deceleration above max speed on ground | 1800 px/s² |
| Default maximum horizontal speed | 160 px/s |
| Lit maximum horizontal speed | 225 px/s |
| Dizzy maximum horizontal speed | 100 px/s |
| Ground friction | 2000 px/s² |
| Air friction | 1750 px/s² |
| Launched air friction | 0 px/s² |
| Gravity | 980 px/s² |
| Maximum fall speed | 400 px/s |
| Normal jump takeoff speed | 220 px/s |
| Coyote time | 0.1 seconds / 100 ms |
| Maximum additional air jumps | 1 |
| Water maximum speed | 100 px/s |
| Water gravity | 490 px/s² |

The `lit_jump_speed` and `lit_jump_height` values are derived from exported scene/resource settings and have no literal defaults in the script. No values are invented for them.

## Native PSP implementation status
`port/gameplay/player_motion.c` implements the initial kinematic subset. Eight host-side tests pass.

`port/gameplay/collision_world.c` adds swept AABB collision against static axis-aligned rectangles, collision-side flags, and sliding along the unblocked axis. Three host-side tests pass. This is a prototype, not a faithful replacement for Godot ShapeCast2D: it does not yet support slopes, arbitrary collision shapes, initial-overlap recovery, or moving-object push propagation.

The PSP EBOOT is a controller-driven **physics test harness**, not a playable MONOMOON scene. Rolling, sliding, climbing, swimming, launchers, crush behavior, platforms, animation, particles, audio, and full level integration remain unimplemented.
