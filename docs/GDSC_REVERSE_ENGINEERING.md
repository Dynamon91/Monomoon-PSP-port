# GDSC script-container reverse-engineering milestone

## Completed
- Implemented `tools/unpack_gdsc.py`, a repeatable, lossless extractor for the compressed payload in Godot GDSC resources.
- Ran it against the recovered MONOMOON resource tree.
- Result: **610 of 610** compiled script containers decompressed successfully; zero failures.
- All 610 report bytecode version **101**.
- Total decompressed payload: **6,786,280 bytes** (about 6.47 MiB).
- The largest payloads include the player movement controller, map controller, console commands, mesh-book UI, and game manager.

## What this establishes
The compressed container layer has been removed and the resulting byte streams are available for bytecode-format analysis. Script paths and names provide useful subsystem mapping.

## What it does not establish
This is **not** a GDScript decompiler. The payloads still contain compiled/tokenized bytecode. No gameplay logic has been translated into C/C++ yet, and no original game scene is playable on PSP as a result of this milestone.

## Reproduce
```sh
python3 tools/unpack_gdsc.py /path/to/MONOMOON_recovered /path/to/gdsc_unpacked
```
Requires Python 3 and the `zstd` command-line utility.

## Next reverse-engineering work
1. Map bytecode version 101 structures and token encodings.
2. Recover function boundaries, constants, identifiers, and call relationships.
3. Prioritize player movement, physics, world/room loading, state, and save logic.
4. Pair recovered script information with serialized scene node/property data.
5. Only then implement corresponding native PSP systems and verify behavior against the original build.
