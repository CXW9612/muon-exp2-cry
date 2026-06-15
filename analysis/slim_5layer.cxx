// slim_5layer.cxx — extract 5-layer penetration events from muon_exp2 ntuple
// Usage: root -l -q 'slim_5layer.cxx("input.root", "output.root")'
//        root -l -q 'slim_5layer.cxx'   (uses defaults)

#include <iostream>
#include <vector>
#include <TFile.h>
#include <TTree.h>

// ── Branch data holders ──
// Scalars
int evt_id, n_primary, nHit, nSteps;

// Vectors — hit
std::vector<double> *hit_edep   = nullptr;
std::vector<double> *hit_x      = nullptr;
std::vector<double> *hit_y      = nullptr;
std::vector<double> *hit_z      = nullptr;
std::vector<double> *hit_time   = nullptr;
std::vector<int>    *hit_copyNo = nullptr;
std::vector<int>    *hit_trackID = nullptr;
std::vector<int>    *hit_pdg    = nullptr;
std::vector<int>    *hit_parentID = nullptr;

// Vectors — primary
std::vector<int>    *prim_pdg    = nullptr;
std::vector<double> *prim_energy = nullptr;
std::vector<double> *prim_x      = nullptr;
std::vector<double> *prim_y      = nullptr;
std::vector<double> *prim_z      = nullptr;
std::vector<double> *prim_px     = nullptr;
std::vector<double> *prim_py     = nullptr;
std::vector<double> *prim_pz     = nullptr;

// Vectors — steps
std::vector<int>    *step_trackID  = nullptr;
std::vector<int>    *step_parentID = nullptr;
std::vector<int>    *step_pdg      = nullptr;
std::vector<int>    *step_number   = nullptr;
std::vector<double> *step_x        = nullptr;
std::vector<double> *step_y        = nullptr;
std::vector<double> *step_z        = nullptr;
std::vector<double> *step_time     = nullptr;
std::vector<double> *step_ke       = nullptr;
std::vector<double> *step_edep     = nullptr;
std::vector<double> *step_length   = nullptr;
std::vector<int>    *step_copyNo   = nullptr;


void slim_5layer(
    TString inFile = "/lustre/collider/wuchonghao/muon_exp/simulation/muon_exp_100k_vacuum.root",
    TString outFile = "/lustre/collider/wuchonghao/muon_exp/simulation/muon_exp_100k_vacuum_slim.root"
) {
    // ── Auto-generate output name ──
    if (outFile == "") {
        outFile = inFile;
        outFile.ReplaceAll(".root", "_slim.root");
    }

    // ── Open input ──
    TFile *f = TFile::Open(inFile);
    if (!f || f->IsZombie()) {
        std::cerr << "ERROR: cannot open " << inFile << std::endl;
        return;
    }
    TTree *t = (TTree*)f->Get("events");
    if (!t) {
        std::cerr << "ERROR: no tree 'events' in " << inFile << std::endl;
        f->Close();
        return;
    }

    std::cout << "[slim] Input: " << inFile << std::endl;
    std::cout << "[slim] Total events: " << t->GetEntries() << std::endl;

    // ── Set branch addresses (ALL branches, so CloneTree copies everything) ──
    t->SetBranchStatus("*", 1);  // activate all branches

    // Scalars
    t->SetBranchAddress("evt_id",    &evt_id);
    t->SetBranchAddress("n_primary", &n_primary);
    t->SetBranchAddress("nHit",      &nHit);
    t->SetBranchAddress("nSteps",    &nSteps);

    // Hit vectors
    t->SetBranchAddress("hit_edep",     &hit_edep);
    t->SetBranchAddress("hit_x",        &hit_x);
    t->SetBranchAddress("hit_y",        &hit_y);
    t->SetBranchAddress("hit_z",        &hit_z);
    t->SetBranchAddress("hit_time",     &hit_time);
    t->SetBranchAddress("hit_copyNo",   &hit_copyNo);
    t->SetBranchAddress("hit_trackID",  &hit_trackID);
    t->SetBranchAddress("hit_pdg",      &hit_pdg);
    t->SetBranchAddress("hit_parentID", &hit_parentID);

    // Primary vectors
    t->SetBranchAddress("prim_pdg",    &prim_pdg);
    t->SetBranchAddress("prim_energy", &prim_energy);
    t->SetBranchAddress("prim_x",      &prim_x);
    t->SetBranchAddress("prim_y",      &prim_y);
    t->SetBranchAddress("prim_z",      &prim_z);
    t->SetBranchAddress("prim_px",     &prim_px);
    t->SetBranchAddress("prim_py",     &prim_py);
    t->SetBranchAddress("prim_pz",     &prim_pz);

    // Step vectors
    t->SetBranchAddress("step_trackID",  &step_trackID);
    t->SetBranchAddress("step_parentID", &step_parentID);
    t->SetBranchAddress("step_pdg",      &step_pdg);
    t->SetBranchAddress("step_number",   &step_number);
    t->SetBranchAddress("step_x",        &step_x);
    t->SetBranchAddress("step_y",        &step_y);
    t->SetBranchAddress("step_z",        &step_z);
    t->SetBranchAddress("step_time",     &step_time);
    t->SetBranchAddress("step_ke",       &step_ke);
    t->SetBranchAddress("step_edep",     &step_edep);
    t->SetBranchAddress("step_length",   &step_length);
    t->SetBranchAddress("step_copyNo",   &step_copyNo);

    // ── Clone tree structure ──
    TFile *out = TFile::Open(outFile, "RECREATE");
    TTree *outTree = t->CloneTree(0);

    // ── Event loop ──
    Long64_t nTotal   = t->GetEntries();
    Long64_t nPassed  = 0;
    Long64_t nNoHits  = 0;

    // scintIdx values for the 5 layers: 1=L0, 2=L1, 3=L3, 4=L4, 5=L5
    const int required_layers[5] = {1, 2, 3, 4, 5};

    for (Long64_t ev = 0; ev < nTotal; ev++) {
        t->GetEntry(ev);

        if (ev % 10000 == 0) {
            std::cout << "[slim] processed " << ev << " / " << nTotal
                      << "  (" << nPassed << " passed)" << std::endl;
        }

        if (nHit == 0) {
            nNoHits++;
            continue;
        }

        // Check which scintIdx layers have hits
        bool layer_hit[6] = {false};  // index by scintIdx 1..5
        for (int i = 0; i < hit_copyNo->size(); i++) {
            int cn = (*hit_copyNo)[i];
            int scintIdx;
            if (cn >= 10000) {
                scintIdx = cn / 10000;   // Y bar
            } else {
                scintIdx = cn / 1000;    // X bar
            }
            if (scintIdx >= 1 && scintIdx <= 5) {
                layer_hit[scintIdx] = true;
            }
        }

        // Require all 5 layers hit
        bool all5 = true;
        for (int i = 0; i < 5; i++) {
            if (!layer_hit[required_layers[i]]) {
                all5 = false;
                break;
            }
        }

        if (all5) {
            outTree->Fill();
            nPassed++;
        }
    }

    // ── Write and close ──
    outTree->Write();
    out->Close();
    f->Close();

    std::cout << "\n[slim] Done." << std::endl;
    std::cout << "[slim] Total:        " << nTotal << std::endl;
    std::cout << "[slim] No hits:      " << nNoHits << std::endl;
    std::cout << "[slim] 5-layer pass: " << nPassed
              << "  (" << 100.0 * nPassed / nTotal << "%)" << std::endl;
    std::cout << "[slim] Output: " << outFile << std::endl;
}
