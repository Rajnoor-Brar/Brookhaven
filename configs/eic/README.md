# configs/eic: EIC photoproduction and the ZEUS validation

Two studies of inclusive-jet photoproduction, Pythia 8.318 and Sherpa 3.0.5 into Rivet:

- **EIC photoproduction:** e- p at the EIC's eight beam settings, `photo_eic`, no data.
- **ZEUS validation:** e+ p at HERA (27.5x920 GeV) against ZEUS 2012 (`ZEUS_2012_I1116258`).

Each concern has its own file: the physics, the look of the pages, the report. Imports are found beside the
file naming them.

| File | Holds | Used by |
|---|---|---|
| `common.toml` | the generators, the EIC beams and energies, the PDFs | every errand file |
| `plot.toml` | backends, formats, each PDF's colour, each generator's line, generator × PDF sets | the `*_plot.toml` files |
| `photoproduction.toml` | **errand** `photoproduction`: polarisation, its configurations | `heimdall run eic/photoproduction <cfg>` |
| `photoproduction_plot.toml` | its sets: energies, generators, PDFs, polarisation, one axis a page | `photoproduction.toml` |
| `reports/photoproduction_report.toml` | its report: what was run, the numbers, the beam settings | its `[report] template` |
| `reports/photoproduction_{pdf,polarisation,generators}_report.toml` | that report, then one axis more | `heimdall report` by hand |
| `zeus.toml` | HERA's beams, the eight PDFs, Rivet's ZEUS analysis, the cards | the `zeus_*` errand files |
| `zeus_plot.toml` | ZEUS's data, y ranges, colours, every ZEUS set | the `zeus_*` errand files |
| `zeus_validation.toml` | **errand** `zeus_validation`: generators × PDFs, MPI on/off | `heimdall run eic/zeus_validation <cfg>` |
| `zeus_pythia.toml` | **errand** `zeus_pythia`: pT0Ref, the lepton's QED shower and PDF | `heimdall run eic/zeus_pythia <cfg>` |
| `zeus_sherpa.toml` | **errand** `zeus_sherpa`: FastjetFinder DR and algorithm | `heimdall run eic/zeus_sherpa <cfg>` |
| `zeus_test.toml` | **errand** `zeus_test`: 10k events, four PDFs, Pythia | `heimdall run eic/zeus_test test` |
| `reports/zeus_report.toml` | the ZEUS report: what was run, the numbers, the PDFs, the rest of the analysis | `zeus_pythia`, `zeus_sherpa` |
| `reports/zeus_validation_report.toml` | that, then Pythia against Sherpa, in one pool | `zeus_validation` |
| `reports/zeus_{mpi,ptref,lepton,jets}_report.toml` | that, then one axis more | `heimdall report` by hand |

Cards: `photo.cmnd`, `photo.sherpa.yaml` (EIC), `zeus.cmnd`, `zeus.yaml` (HERA). Sherpa runs the resolved part
alone, and Pythia direct and resolved: keep that difference in any comparison of the two.

## Reports

A Run's report is its errand's recipe. An axis only some configurations vary has its own recipe, which lays
its sections over the errand's:

```bash
heimdall report eic/reports/zeus_validation_report.toml eic/zeus_validation/14_generator_pdf
heimdall report eic/reports/zeus_ptref_report.toml eic/zeus_pythia/01_pdf_ptref
heimdall report eic/reports/zeus_jets_report.toml eic/zeus_sherpa/01_sherpa_pdf_dr_alg
heimdall report eic/reports/photoproduction_polarisation_report.toml eic/photoproduction/01_polarisation_energies
```

Add `--list` to see what one would hold, or `-o <folder>` to build it outside `reports/`.

A Run keeps the `[plot]` it was drawn with, in its `plot.toml`. A Run made before these files has none of the
one-axis sets, so its report leaves those sections out. To take today's `[plot]` into it, without rerunning or
redrawing anything:

```bash
heimdall plot eic/zeus_validation --style-sync eic/zeus_validation --plan
```

Leave out `--plan` to write it, and add `--replot` to redraw too.

## What is kept elsewhere

The DIS, shower, jet and two-stream baseline studies, and the never-run `configs/zeus/`, were removed on
2026-11-11. They are in git at the commit before the restructure. Their Runs in `results/` are untouched.
