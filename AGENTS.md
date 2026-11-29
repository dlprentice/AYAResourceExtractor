# AYAResourceExtractor (fork): agent guide

Read this before changing anything. It is the only instruction file in the repo; `CLAUDE.md` just points here.

## What this is

David's fork of Stuart Gillam's `stuart73/AYAResourceExtractor`: a Windows tool that extracts the models in the
PC *Battle Engine Aquila* `.aya` resource files and writes FBX files plus PNG textures. `README.md` is Stuart's
description of what it does and its limits (static single objects, no animation or bones).

Licensing is mixed and must not be treated as MIT-only: root `LICENSE.txt` is an unfilled MIT template
(`Copyright (c) [year] [fullname]`), `Code/DDSTextureUncompress/DDSreader.h` and `DDSReader.cpp` declare
GPL-3.0 (`license: GPL3, see license.txt`, though `license.txt` is absent from the repository), `Code/ZLib/`
is zlib-licensed (Mark Adler), and `Code/Fbx/*.cs` carries no embedded license file.

One Visual Studio 2022 solution, `Code/AyaResourceExtractor/AYAResourceExtractor.sln`, holds five projects:
`AYAResourceExtractor` (C# WinForms, `net6.0-windows`: the app, `.aya` uncompressor, model and texture
extractors, FBX exporter), `Fbx` (C#, hamish-milne), `ZLib` (C, Mark Adler) and the C++/CLI glue `ZLibWrapper`
and `DDSTextureUncompress` (DDS reader by Juho Peltonen). `BoxWithTextures.fbx` is a required runtime
24-material Blender 3.5 template box loaded by `Code/AyaResourceExtractor/FbxModelExporter.cs` when exporting
FBX meshes. The only build instructions that exist are the README's: open the solution in Visual Studio 2022 on
Windows. WinForms and C++/CLI do not build on Linux, so nothing here is built or run on Linux.

Remotes: `origin` is `dlprentice/AYAResourceExtractor` (default branch `main`), `upstream` is
`stuart73/AYAResourceExtractor` (branch `master`). Relative to upstream `4e04952`, the fork delta consists of:

- `Code/DDSTextureUncompress/DDSTextureUncompress.cpp`: David's patch (starting at `53b10b0`, fixing the DDS
  copy loop for non-square textures and adding bounds and memory-lifetime guards).
- Fork-only files: `.gitignore`, `AGENTS.md`, and `CLAUDE.md`.

## How it is used

- `Onslaught-Career-Editor` vendors this fork as the submodule `references/AYAResourceExtractor` (pinned at
  `53b10b0`) as its source reference for the `.aya` format, and scans it with `npm run test:safety` (including
  an exact SHA-256 allowlist entry for `BoxWithTextures.fbx`).
- `onslaught-preservation/formats/aya-resource-extractor-source-audit.md` holds the source and removed-release
  audit (recording the audited `53b10b0` pin and inventorying the repository's files).

## Rules

- Treat upstream files as reference code: no reformatting, renaming or cleanup. The two
  `AYAResourceExtractor - Backup*.csproj` files are stray upstream artifacts inventoried in
  `onslaught-preservation/formats/aya-resource-extractor-source-audit.md`; removing them would be an upstream
  divergence / pin bump, not a tidy-up.
- Useful feature branches and repo-local worktrees are allowed. Push small verified changes to the existing
  origin; do not force-push. If an authorized task also adopts changed extractor source in
  `Onslaught-Career-Editor`, update its `references/AYAResourceExtractor` submodule pointer, run
  `npm run test:safety`, and update `onslaught-preservation/formats/aya-resource-extractor-source-audit.md` if
  source-pin claims change. A guide-only change needs a diff check, not a consumer pin bump or Windows build.
  Do not advance reference pins as a side effect.
- Never rewrite history here: the pins must always resolve. Take upstream changes with `git fetch upstream` and a
  merge of `upstream/master` into `main`, not a rebase (`pull.rebase = false`).
- Keep `LICENSE.txt` and the third-party attributions in `README.md`. Nothing here needs `local-data/`.
