# AYAResourceExtractor (fork): agent guide

Read any ancestor `AGENTS.md` files above this Git root first.

## What this is

David's fork of `stuart73/AYAResourceExtractor`: a Windows tool that extracts *Battle Engine Aquila* `.aya` models
into FBX meshes and PNG textures (`README.md` documents its scope and static-object limits).

- **Mixed licensing (not MIT-only):** root `LICENSE.txt` is an unfilled MIT template,
  `Code/DDSTextureUncompress/DDSreader.h` and `DDSReader.cpp` declare GPL-3.0, `Code/ZLib/` is zlib-licensed, and
  `Code/Fbx/*.cs` carries no embedded license file.
- **Windows-only build:** `Code/AyaResourceExtractor/AYAResourceExtractor.sln` (Visual Studio 2022, five projects:
  C# WinForms `AYAResourceExtractor` on `net6.0-windows`, `Fbx`, `ZLib`, C++/CLI `ZLibWrapper` and
  `DDSTextureUncompress`). `BoxWithTextures.fbx` is a required runtime 24-material Blender template loaded by
  `FbxModelExporter.cs`. Nothing here builds or runs on Linux.
- **Remotes & fork delta:** `origin` is `dlprentice/AYAResourceExtractor` (`main`); `upstream` is
  `stuart73/AYAResourceExtractor` (`master`). Relative to `upstream/master` (`4e04952`), the delta is David's
  `Code/DDSTextureUncompress/DDSTextureUncompress.cpp` patch (`53b10b0`+: non-square texture copy, bounds and
  memory-lifetime guards) plus fork-only `.gitignore` and `AGENTS.md`.
- **Audit reference:** `onslaught-preservation/formats/aya-resource-extractor-source-audit.md` inventories this repo
  and records the audited `53b10b0` pin.

## Rules

- **Treat upstream files as reference code:** No reformatting, renaming or cleanup. Leave the two stray upstream
  `AYAResourceExtractor - Backup*.csproj` files untouched (removing them diverges from upstream and invalidates the
  audit inventory).
- **Never rewrite history:** Take upstream updates with `git fetch upstream` and merge `upstream/master` into `main`
  — never rebase (`pull.rebase = false`). Audited commits must always resolve.
- **Keep guide edits standalone:** A guide-only edit needs a diff check, not a Windows build or audit pin bump; update
  `onslaught-preservation/formats/aya-resource-extractor-source-audit.md` only when source-pin claims change.
- **Preserve provenance:** Keep `LICENSE.txt` and `README.md` third-party attributions intact. No `local-data/` needed.
