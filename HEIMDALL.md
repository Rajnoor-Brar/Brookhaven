# Brookhaven

A Heimdall work dir (made by `heimdall setup` on 2026-10-14). Heimdall, the framework and its stack, is
elsewhere: `heimdall where` says which one this shell uses. Its manual is `$HEIMDALL/docs/README.md`.

| Folder | Holds | In git |
|---|---|---|
| `configs/<Project>/` | run TOMLs and their cards (`.cmnd`, `.in`, `.yaml`, …) | yes |
| `modules/<Project>/` | your programs (`X.cc` → `build/<Project>/X.exe`) and Rivet analyses (`Rivet/<x>.cc`) | yes |
| `datasets/` | input files a run reads (`data = "…"`): small ones tracked; large ones listed in `datasets.toml` (url, sha256), which `heimdall setup .` fetches | yes |
| `decks/<deck>/` | your decks (`deck.md`, `deck.toml`), built into `reports/<deck>/` by `hep deck <deck>` | yes |
| `results/` | what runs produce: the points' products and the pages | no |
| `records/` | what runs recorded: each point's provenance, identity and completion; keep it with `results/` | no |
| `logs/` | each point's cards, logs and FIFOs; journals: safe to delete (`heimdall clean`) | no |
| `.cache/` | prepare caches, card checks, converted data: rebuilt when needed | no |
| `reports/` | the decks' slides, as `hep deck` builds them | no |
| `build/` | compiled modules and Rivet plugins (`heimdall build`) | no |

```bash
heimdall ls                          # every config and its configurations
heimdall build                       # compile modules/
heimdall run <Project>/<config>      # plan and run (add --plan to look first)
```

Git keeps no empty folders: after a fresh clone, `heimdall setup .` makes the missing ones again, and
fetches the files `datasets.toml` lists. `heimdall setup . --refresh` brings this file, `CLAUDE.md` and the
`Makefile` up to date with Heimdall's template.
