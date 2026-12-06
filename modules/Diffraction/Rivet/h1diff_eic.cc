// -*- C++ -*-
// h1diff_eic — diffractive dijet photoproduction with a leading proton, H1 2015's selection at any ep beams.
//
// A copy of H1_2015_I1343110 (C. O. Rasmussen, I. Helenius) for EIC beam settings. Rivet refuses the original
// away from 27.5 GeV e+ on 920 GeV p (its .info's Beams and Energies); this one declares e- and e+ on p at any
// energy. Photoproduction only (H1's d12-d19, same names and, by default, the same bins); the DIS objects and the
// sqrt(s) objects are left out. The cuts are analysis options (defaults: H1's):
//
//   XPMIN, XPMAX   x_IP window of the leading proton          (0.010, 0.024: the VFPS acceptance)
//   TMAX           |t| upper edge in GeV^2                     (0.6)
//   Q2MAX          photon virtuality upper edge in GeV^2       (2.0)
//   YMIN, YMAX     inelasticity window                         (0.2, 0.7)
//   ETJ1, ETJ2     leading and second jet E_T in GeV, gamma p frame (5.5, 4.0)
//   ETAMIN, ETAMAX jet pseudorapidity window in the lab, +z = the proton's direction (-1.0, 2.5)
//   ZPMAX          z_IP upper edge                             (0.8)
//
// With the default x_IP window, M_X^2 ~ x_IP W^2 leaves almost no dijets below sqrt(s) ~ 80 GeV; a wider window
// (XPMAX ~ 0.1) opens the lower EIC energies. d13 (dsigma/dx_IP) keeps H1's bins at the default window and takes
// eight equal bins over [XPMIN, XPMAX] otherwise.

#include "Rivet/Analysis.hh"
#include "Rivet/Projections/DISDiffHadron.hh"
#include "Rivet/Projections/DISFinalState.hh"
#include "Rivet/Projections/DISKinematics.hh"
#include "Rivet/Projections/FastJets.hh"
#include "Rivet/Projections/FinalState.hh"

namespace Rivet {

  class h1diff_eic : public Analysis {
  public:

    RIVET_DEFAULT_ANALYSIS_CTOR(h1diff_eic);

    void init() {
      _xpmin  = getOption<double>("XPMIN", 0.010);
      _xpmax  = getOption<double>("XPMAX", 0.024);
      _tmax   = getOption<double>("TMAX", 0.6);
      _q2max  = getOption<double>("Q2MAX", 2.0);
      _ymin   = getOption<double>("YMIN", 0.2);
      _ymax   = getOption<double>("YMAX", 0.7);
      _etj1   = getOption<double>("ETJ1", 5.5);
      _etj2   = getOption<double>("ETJ2", 4.0);
      _etamin = getOption<double>("ETAMIN", -1.0);
      _etamax = getOption<double>("ETAMAX", 2.5);
      _zpmax  = getOption<double>("ZPMAX", 0.8);

      declare(DISKinematics(), "Kinematics");
      declare(DISFinalState(DISFrame::LAB), "FSLab");
      declare(FastJets(DISFinalState(DISFrame::HCM), fastjet::JetAlgorithm::kt_algorithm,
                       fastjet::RecombinationScheme::pt_scheme, 1.0, JetMuons::ALL, JetInvisibles::NONE,
                       nullptr),
              "DISFSJets");
      declare(DISDiffHadron(), "Hadron");

      // H1's bins (its reference file), under its object names
      const bool h1Window = fuzzyEquals(_xpmin, 0.010) && fuzzyEquals(_xpmax, 0.024);
      vector<double> xpEdges{0.010, 0.014, 0.019, 0.024};
      if (!h1Window) {
        xpEdges.clear();
        for (int i = 0; i <= 8; ++i) xpEdges.push_back(_xpmin + i * (_xpmax - _xpmin) / 8.);
      }
      book(_h_z,     "d12-x01-y01", vector<double>{0.0, 0.2, 0.4, 0.6, 0.8});
      book(_h_xPom,  "d13-x01-y01", xpEdges);
      book(_h_y,     "d14-x01-y01", vector<double>{0.20, 0.32, 0.44, 0.56, 0.70});
      book(_h_xGam,  "d15-x01-y01", vector<double>{0.0, 0.3, 0.6, 0.8, 1.0});
      book(_h_Etj1,  "d16-x01-y01", vector<double>{5.5, 7.0, 8.5, 10.0, 14.5});
      book(_h_MX,    "d17-x01-y01", vector<double>{10., 20., 28., 36.});
      book(_h_dEta,  "d18-x01-y01", vector<double>{0.0, 0.5, 1.0, 1.5, 2.0});
      book(_h_avEta, "d19-x01-y01", vector<double>{-1.0, -0.45, -0.05, 0.25, 0.65});
    }

    void analyze(const Event& event) {
      const DISKinematics& kin = apply<DISKinematics>(event, "Kinematics");
      if (kin.failed()) vetoEvent;
      Particle hadronOut, hadronIn;
      try {
        const DISDiffHadron& diffhadr = apply<DISDiffHadron>(event, "Hadron");
        hadronOut = diffhadr.out();
        hadronIn  = diffhadr.in();
      }
      catch (const Error& e) {
        vetoEvent;
      }

      // +z = the proton's direction, as at H1
      const int dir = kin.orientation();
      const double y = kin.y(), Q2 = kin.Q2();
      if (!(Q2 < _q2max * GeV2 && inRange(y, _ymin, _ymax))) vetoEvent;

      // The leading proton: xPom = 1 - E'/E, t = (P - P')^2
      const double abst = abs((hadronIn.mom() - hadronOut.mom()).mass2());
      const double xPom = 1. - hadronOut.energy() / hadronIn.energy();
      if (abst > _tmax * GeV2) vetoEvent;
      if (!inRange(xPom, _xpmin, _xpmax)) vetoEvent;

      // Jets found in the gamma p (HCM) frame, the eta cut applied in the lab
      Jets jets = apply<FastJets>(event, "DISFSJets").jets(Cuts::Et > _etj2 * GeV, cmpMomByEt);
      if (jets.size() < 2) vetoEvent;
      if (jets[0].Et() < _etj1 * GeV) vetoEvent;
      const double EtJet1 = jets[0].Et();

      const LorentzTransform boost = kin.boostHCM();
      for (int i = 0; i < 2; ++i) {
        jets[i].transformBy(boost.inverse());
        if (!inRange(dir * jets[i].eta(), _etamin, _etamax)) vetoEvent;
      }

      double sumE(0.), sumPz(0.);
      FourMomentum tot_mom;
      for (const Particle& part : apply<FinalState>(event, "FSLab").particles()) {
        if (part.genParticle() != hadronOut.genParticle()) {
          sumE += part.energy();
          sumPz += part.pz();
          tot_mom += part.mom();
        }
      }
      const double EplusPz = sumE + dir * sumPz;
      const double EminusPz = sumE - dir * sumPz;
      const double M2X = tot_mom.mass2();

      const double deltaEtaJets = abs(dir * jets[0].eta() - dir * jets[1].eta());
      const double avgEtaJets = 0.5 * (dir * jets[0].eta() + dir * jets[1].eta());

      const FourMomentum pj = jets[0].momentum() + jets[1].momentum();
      const double zPomJets = (pj.E() + dir * pj.pz()) / EplusPz;
      const double xGamJets = (pj.E() - dir * pj.pz()) / EminusPz;
      if (zPomJets > _zpmax) vetoEvent;

      _h_z->fill(zPomJets);
      _h_xPom->fill(xPom);
      _h_y->fill(y);
      _h_xGam->fill(xGamJets);
      _h_Etj1->fill(EtJet1);
      _h_MX->fill(sqrt(M2X) / GeV);
      _h_dEta->fill(deltaEtaJets);
      _h_avEta->fill(avgEtaJets);
    }

    void finalize() {
      const double norm = crossSection() / picobarn / sumOfWeights();
      scale({_h_z, _h_xPom, _h_y, _h_xGam, _h_Etj1, _h_MX, _h_dEta, _h_avEta}, norm);
    }

  private:

    double _xpmin, _xpmax, _tmax, _q2max, _ymin, _ymax, _etj1, _etj2, _etamin, _etamax, _zpmax;
    Histo1DPtr _h_z, _h_xPom, _h_y, _h_xGam, _h_Etj1, _h_MX, _h_dEta, _h_avEta;
  };

  RIVET_DECLARE_PLUGIN(h1diff_eic);

}
