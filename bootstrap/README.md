# PSP native motion and collision harness

This is an early native PSPSDK engineering build. It is **not a playable MONOMOON level**.

Build with PSPSDK configured:

```sh
make clean
make
```

Output: `EBOOT.PBP`.

Controls: analog stick/D-pad to move, Cross to jump, Start to exit. The motion constants were recovered from the original compiled movement/input scripts. The harness demonstrates only a kinematic subset over a flat test floor; it does not load original scenes or assets.

## Native modules

- `port/gameplay/player_motion.c`: initial player kinematics, including acceleration, friction, gravity, jump buffering, coyote time, and one additional air jump.
- `port/gameplay/collision_world.c`: swept AABB collision against static axis-aligned rectangles, collision-side flags, and tangential sliding. It is not yet a full port of the original ShapeCast2D and dynamic push solver.

## Host regression tests

```sh
gcc -std=c99 -Wall -Wextra -Werror -Iport/gameplay port/gameplay/player_motion.c tests/test_player_motion.c -lm -o tests/test_player_motion
tests/test_player_motion
gcc -std=c99 -Wall -Wextra -Werror -Iport/gameplay port/gameplay/collision_world.c tests/test_collision_world.c -lm -o tests/test_collision_world
tests/test_collision_world
```

Expected results: 8 player-motion tests and 3 collision tests pass.
