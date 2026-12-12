# MONOMOON player movement — recovered source specification

Source basis: reconstructed `gg/scripts/game/player/movement_controller.gdc` and `input_model.gdc` from the supplied Godot export. These values are source-derived; comments and original formatting are not retained in compiled token streams.

## Input model
- Horizontal and vertical axes use a **0.4 deadzone**.
- The horizontal helper returns -1, 0, or +1 after the deadzone.
- The vector helper normalizes only when vector length squared exceeds 1.
- Jump buffering is **100 ms**.
- Jump can also be mapped to Up when `up_is_jump` is enabled.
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
| Coyote time | 100 ms |
| Maximum additional air jumps | 1 |
| Water maximum speed | 100 px/s |
| Water gravity | 490 px/s² |

The lit jump speed/height are set through exported scene/resource values and have no literal default in the script. The PSP prototype does not invent them.

## Native implementation
`bootstrap/port/gameplay/player_motion.c` implements the first kinematic subset: state-specific speed caps, acceleration, ground/air friction, gravity, fall cap, jump buffer, coyote window, and one additional air jump. Eight host-side tests pass.

The PSP EBOOT exposes this module through a controller-driven **physics test harness**. It is not a playable MONOMOON level. Collision geometry, slopes, platform interaction, squash/crush, rolling, sliding, climbing, swimming, launchers, animations, particles, and audio remain to be ported and validated.
