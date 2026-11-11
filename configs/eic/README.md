# EIC electron–proton generator configurations

This package was taken from `Tail-HEP:~/Github/Brookhaven/configs/eic` on
2026-10-15, with `zeus.toml` and `zeus.cmnd` added for HERA/ZEUS validation.
It targets Heimdall schema 3 explicitly. The copied source files did not pin a
schema and are currently interpreted as an incompatible newer schema, so every
TOML in this package pins `schema = 3`; importing TOMLs also declare their
own `project = "eic"` as that schema requires.

Copy this directory as `configs/eic` in a Heimdall work directory, then run
`heimdall check` before generating events.

The primary entry point is `baseline.toml`. Every point runs **both** physical
event streams and their analyses:

- `baseline_dis.cmnd` / `baseline_dis.sherpa.yaml`: NC DIS, its final-state
  shower and identified-particle analyses.
- `baseline_photo.cmnd` / `baseline_photo.sherpa.yaml`: quasi-real-photon
  photoproduction plus inclusive-jet analyses.

They must remain two streams, particularly for Sherpa: DIS has a
monochromatic lepton beam while photoproduction uses its EPA spectrum. They
are nevertheless one configuration, one sweep interface, and both are active
at every point. Each point produces `dis.{yoda,root}` and `photo.{yoda,root}`.

`baseline.toml` exposes the requested generator, energy, PDF, generator ×
energy, Sherpa-only polarisation, generator × polarisation, and energy ×
polarisation configurations. It also retains practical settings from the
legacy EIC study: Pythia DIS recoil, jet radius, photoproduction pT-hat, MPI
pT0 reference, and MPI on/off.

The retained channel-specific TOMLs are diagnostic/reference studies:

- `dis.toml`: neutral-current DIS.
- `showers.toml`: DIS final-state shower and hadronisation observables, with
  Pythia recoil comparison.
- `photoproduction.toml`: quasi-real-photon photoproduction sweeps.
- `jets.toml`: EIC inclusive photoproduction jets.
- `zeus.toml`: 27.5 GeV e+ on 920 GeV p photoproduction, compared against
  `ZEUS_2012_I1116258` data supplied by Rivet. Its `ptref` configuration is a
  Pythia-only MPI pT0Ref scan from 2.4 to 4.0 GeV in 0.2 GeV steps.

All EIC energy scans use the full `(5, 9, 10, 18) GeV × (130, 275) GeV`
electron × proton grid. The supported proton-PDF points are NNPDF 2.3 LO/NLO,
MSTW 2008 LO, and PDF4LHC21. Sherpa-only electron longitudinal polarisation
points are unpolarised, +65%, +70%, and +75%.

For `photo.sherpa.yaml`, the direct/resolved treatment is intentionally not
identical to Pythia: Sherpa runs the resolved component and currently disables
Amisic MPI. The card documents both differences; they must be retained in any
physics comparison.
