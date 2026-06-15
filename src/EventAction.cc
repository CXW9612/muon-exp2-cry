#include "EventAction.hh"
#include "RunAction.hh"
#include "SteppingAction.hh"
#include "ScintillatorHit.hh"

#include <G4Event.hh>
#include <G4SDManager.hh>
#include <G4HCofThisEvent.hh>
#include <G4PrimaryVertex.hh>
#include <G4PrimaryParticle.hh>
#include <G4SystemOfUnits.hh>

#ifndef MUONEXP2_VIS_ONLY
#include <TTree.h>
#endif

EventAction::EventAction() {}
EventAction::~EventAction() {}

void EventAction::BeginOfEventAction(const G4Event*) {
#ifndef MUONEXP2_VIS_ONLY
    SteppingAction::ClearStepData();
#endif
}

void EventAction::EndOfEventAction(const G4Event* event) {
#ifndef MUONEXP2_VIS_ONLY
    if (!fRunAction) return;
    auto tree = fRunAction->GetTree();
    auto file = fRunAction->GetFile();
    if (!tree || !file) return;

    // ── Incident muon info from primary vertex ──
    static int    evt_id = 0;
    static int    n_primary = 0;
    static std::vector<int>    prim_pdg;
    static std::vector<double> prim_energy;   // MeV
    static std::vector<double> prim_x, prim_y, prim_z;  // mm
    static std::vector<double> prim_px, prim_py, prim_pz;

    static bool branchesSetup = false;
    if (!branchesSetup) {
        tree->Branch("evt_id",     &evt_id,     "evt_id/I");
        tree->Branch("n_primary",  &n_primary,  "n_primary/I");
        tree->Branch("prim_pdg",   &prim_pdg);
        tree->Branch("prim_energy",&prim_energy);
        tree->Branch("prim_x",     &prim_x);
        tree->Branch("prim_y",     &prim_y);
        tree->Branch("prim_z",     &prim_z);
        tree->Branch("prim_px",    &prim_px);
        tree->Branch("prim_py",    &prim_py);
        tree->Branch("prim_pz",    &prim_pz);
        branchesSetup = true;
    }

    evt_id = event->GetEventID();
    prim_pdg.clear(); prim_energy.clear();
    prim_x.clear(); prim_y.clear(); prim_z.clear();
    prim_px.clear(); prim_py.clear(); prim_pz.clear();

    for (int iVtx = 0; iVtx < event->GetNumberOfPrimaryVertex(); ++iVtx) {
        auto* vtx = event->GetPrimaryVertex(iVtx);
        if (!vtx) continue;
        for (int iP = 0; iP < vtx->GetNumberOfParticle(); ++iP) {
            auto* prim = vtx->GetPrimary(iP);
            if (!prim) continue;
            prim_pdg.push_back(prim->GetPDGcode());
            prim_energy.push_back(prim->GetKineticEnergy() / MeV);
            prim_x.push_back(vtx->GetX0() / mm);
            prim_y.push_back(vtx->GetY0() / mm);
            prim_z.push_back(vtx->GetZ0() / mm);
            auto mom = prim->GetMomentum();
            prim_px.push_back(mom.x() / MeV);
            prim_py.push_back(mom.y() / MeV);
            prim_pz.push_back(mom.z() / MeV);
        }
    }
    n_primary = (int)prim_pdg.size();
    if (n_primary == 0) return;

    // ── Scintillator hits ──
    int nHits = 0;
    static std::vector<double> hit_edep, hit_x, hit_y, hit_z, hit_time;
    static std::vector<int>    hit_copyNo, hit_trackID, hit_pdg, hit_parentID;

    auto hce = event->GetHCofThisEvent();
    if (hce) {
        auto sdMan = G4SDManager::GetSDMpointer();
        auto hcID = sdMan->GetCollectionID("HitsCollection");
        auto hc = static_cast<ScintillatorHitsCollection*>(hce->GetHC(hcID));
        nHits = hc ? hc->entries() : 0;

        hit_edep.clear(); hit_x.clear(); hit_y.clear(); hit_z.clear();
        hit_time.clear(); hit_copyNo.clear(); hit_trackID.clear();
        hit_pdg.clear(); hit_parentID.clear();

        for (int i = 0; i < nHits; i++) {
            auto hit = (*hc)[i];
            hit_edep.push_back(hit->GetEdep());
            hit_x.push_back(hit->GetPos().x());
            hit_y.push_back(hit->GetPos().y());
            hit_z.push_back(hit->GetPos().z());
            hit_time.push_back(hit->GetTime());
            hit_copyNo.push_back(hit->GetCopyNo());
            hit_trackID.push_back(hit->GetTrackID());
            hit_pdg.push_back(hit->GetPDG());
            hit_parentID.push_back(hit->GetParentID());
        }
    }

    static bool hitBranchesSetup = false;
    if (!hitBranchesSetup) {
        tree->Branch("nHit",       &nHits, "nHit/I");
        tree->Branch("hit_edep",   &hit_edep);
        tree->Branch("hit_x",      &hit_x);
        tree->Branch("hit_y",      &hit_y);
        tree->Branch("hit_z",      &hit_z);
        tree->Branch("hit_time",   &hit_time);
        tree->Branch("hit_copyNo", &hit_copyNo);
        tree->Branch("hit_trackID",&hit_trackID);
        tree->Branch("hit_pdg",    &hit_pdg);
        tree->Branch("hit_parentID",&hit_parentID);
        hitBranchesSetup = true;
    }

    // ── Per-step trajectory data ──
    int nSteps = (int)SteppingAction::step_trackID.size();

    static bool stepBranchesSetup = false;
    if (!stepBranchesSetup) {
        tree->Branch("nSteps",        &nSteps, "nSteps/I");
        tree->Branch("step_trackID",  &SteppingAction::step_trackID);
        tree->Branch("step_parentID", &SteppingAction::step_parentID);
        tree->Branch("step_pdg",      &SteppingAction::step_pdg);
        tree->Branch("step_number",   &SteppingAction::step_number);
        tree->Branch("step_x",        &SteppingAction::step_x);
        tree->Branch("step_y",        &SteppingAction::step_y);
        tree->Branch("step_z",        &SteppingAction::step_z);
        tree->Branch("step_time",     &SteppingAction::step_time);
        tree->Branch("step_ke",       &SteppingAction::step_ke);
        tree->Branch("step_edep",     &SteppingAction::step_edep);
        tree->Branch("step_length",   &SteppingAction::step_length);
        tree->Branch("step_copyNo",   &SteppingAction::step_copyNo);
        stepBranchesSetup = true;
    }

    tree->Fill();
#else
    (void)event;
#endif
}
