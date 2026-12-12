# Large source files: split-upload procedure

GitHub rejects individual regular Git files above 100 MB. The source inputs have therefore been divided into **90 MiB transport parts** in the working environment. Parts are not directly usable game assets; concatenate them in numeric order to reconstruct the original file.

## Source sizes and part counts

| Source | Size | Parts |
|---|---:|---:|
| MONOMOON Android APK | 318,839,410 bytes | 4 |
| MONOMOON.exe | 35,792,384 bytes | 1 |
| MONOMOON.pck | 292,248,096 bytes | 4 |
| PSPDev toolchain archive | 176,661,531 bytes | 2 |
| Recovered resources tar.gz | 270,909,866 bytes | 3 |

SHA-256 values for the original complete files are recorded in `docs/SOURCE_PARTS_MANIFEST.json`.

## Reassembly

Keep each set of parts together, in numeric order, then concatenate:

```sh
cat MONOMOON-v0.6.0-full-apkvision.apk.part* > MONOMOON-v0.6.0-full-apkvision.apk
cat MONOMOON.exe.part* > MONOMOON.exe
cat MONOMOON.pck.part* > MONOMOON.pck
cat pspdev-ubuntu-latest-x86_64.tar.gz.part* > pspdev-ubuntu-latest-x86_64.tar.gz
cat MONOMOON_recovered_resources.tar.gz.part* > MONOMOON_recovered_resources.tar.gz
```

The APK, EXE, PCK, PSPDev parts are currently grouped in folders named after each original file. The resource archive parts are at the root of the generated parts directory.

Verify reconstructed files with SHA-256 using the values in the manifest before deleting or replacing any original.

## Upload status

The splitting operation succeeded locally. **The binary parts have not yet been committed to GitHub.** The current GitHub connector can write text and Git objects but does not expose a direct large binary upload/release-asset operation in this workflow. The aggregate transfer package is too large to attach as one ChatGPT download. Do not treat this guide or manifest as a backup of the actual binary assets.


## Current repository status

The repository contains this guide and the checksum manifest. The 14 binary transport parts were generated in the working environment, but the parts themselves have not been committed or attached to a GitHub Release. Do not treat the repository as a complete source backup until those binary parts are uploaded and verified.

The current part layout is:
- `MONOMOON-v0.6.0-full-apkvision.apk/`: 4 parts
- `MONOMOON.exe/`: 1 part
- `MONOMOON.pck/`: 4 parts
- `pspdev-ubuntu-latest-x86_64.tar.gz/`: 2 parts
- `MONOMOON_recovered_resources.tar.gz.part01-of-03` through `part03-of-03`: 3 parts at the bundle root


## Ready-to-upload archives

A set of 14 ZIP wrappers has been prepared, one per transport part. Each archive is below 100 MB and contains exactly one numbered part while preserving its relative path. Upload these ZIP archives as assets to a GitHub Release named `source-inputs-v1` (rather than committing large binary parts to normal Git history). After downloading the release assets, extract all ZIPs into one folder, then concatenate the extracted numbered parts in order as described above. Keep `MANIFEST.json` and this repository's checksum manifest with the parts.

The ZIP wrappers are transport containers; do not concatenate the ZIP files themselves. The SHA-256 values in `SOURCE_PARTS_MANIFEST.json` apply to the raw extracted parts and reconstructed original source files, not to the ZIP wrappers.

GitHub Release asset upload still requires an authenticated browser action. The connected GitHub integration available here can create repository text files and Git objects, but does not expose a Release-asset upload operation. The prepared archives are therefore ready for you to attach, but are not yet present in the repository's Releases.
