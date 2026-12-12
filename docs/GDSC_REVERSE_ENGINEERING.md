# GDSC script reverse-engineering milestone

## Completed
- Implemented `tools/unpack_gdsc.py`, a lossless extractor for the compressed payload in Godot GDSC resources.
- Decompressed all **610 of 610** compiled script containers; zero failures.
- All scripts report bytecode/tokenizer version **101**.
- Total decompressed payload: **6,786,280 bytes**.
- Implemented `bootstrap/tools/decompile_gdsc_v101.py` to reconstruct readable GDScript token streams.
- Reconstructed **610 of 610** scripts with zero parser failures.
- The player movement and input scripts were inspected and used to build the first native C motion subsystem.

## Scope and limits
The parser restores identifiers, Variant constants, token types, line/column positions, and readable GDScript text. GDSC does not preserve comments or original whitespace, so exact source formatting cannot be recovered. The reconstructed files have not yet been executed in the Godot runtime; a successful parse is not proof of full semantic equivalence.

The container extractor and token reconstructor are separate operations. The first removes Zstandard compression; the second interprets the v101 token buffer.

## Reproduce

```sh
python3 tools/unpack_gdsc.py /path/to/MONOMOON_recovered /path/to/gdsc_unpacked
python3 bootstrap/tools/decompile_gdsc_v101.py /path/to/MONOMOON_recovered /path/to/decompiled_scripts
```

Requires Python 3 and the `zstd` command-line utility.

## Next
1. Validate reconstructed scripts against Godot 4.6.0 parser/runtime where feasible.
2. Recover scene/resource dependencies and serialized node/property data.
3. Translate movement, collision, room streaming, state, and save behavior into native PSP systems.
4. Convert texture/audio formats and implement the renderer and content pipeline.
