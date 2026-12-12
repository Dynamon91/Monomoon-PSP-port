# PSP native motion harness

This is an early native PSPSDK engineering build. It is **not a playable MONOMOON level**.

Build with PSPSDK configured:

```sh
make clean
make
```

Output: `EBOOT.PBP`.

Controls: analog stick/D-pad to move, Cross to jump, Start to exit. Initial motion constants were recovered from the original compiled movement/input scripts. The harness tests the kinematic subset only; no original scene assets or collision geometry are loaded yet.

Host-side regression tests:

```sh
gcc -std=c99 -Wall -Wextra -Werror -Iport/gameplay port/gameplay/player_motion.c tests/test_player_motion.c -lm -o tests/test_player_motion
tests/test_player_motion
```
