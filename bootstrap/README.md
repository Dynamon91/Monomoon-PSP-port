# PSP bootstrap

This is a native PSPSDK diagnostic bootstrap, not playable MONOMOON gameplay.

Build with PSPSDK configured:

```sh
make clean
make
```

Output: `EBOOT.PBP`. The current program initializes PSP debug text, registers an exit callback, reads controller input, and exits on Cross.
