#include "RunAction.hh"
#include "ConfigManager.hh"

#include <G4Run.hh>
#include <cstdlib>

#ifndef MUONEXP2_VIS_ONLY
#include <TFile.h>
#include <TTree.h>
#endif

RunAction::RunAction() {}
RunAction::~RunAction() {
#ifndef MUONEXP2_VIS_ONLY
    if (fFile && fFile->IsOpen()) {
        fFile->Write();
        fFile->Close();
        delete fFile;
    }
#endif
}

void RunAction::BeginOfRunAction(const G4Run*) {
#ifndef MUONEXP2_VIS_ONLY
    const auto& sim = fConfig.Simulation();
    // Resolve output path: relative → prepend $MUON_EXP2_DIR, absolute → as-is
    std::string fname = sim.outputFileName;
    if (!fname.empty() && fname[0] != '/') {
        const char* base = std::getenv("MUON_EXP2_DIR");
        if (base) fname = std::string(base) + "/" + fname;
    }
    if (fname.find(".root") == std::string::npos) fname += ".root";

    // Auto-create parent directory
    auto pos = fname.rfind('/');
    if (pos != std::string::npos) {
        std::string dir = fname.substr(0, pos);
        std::string cmd = "mkdir -p " + dir;
        std::system(cmd.c_str());
    }

    fFile = new TFile(fname.c_str(), "RECREATE");
    fTree = new TTree("events", "Muon Exp2 Events");

    // Dynamic branches will be added in EventAction
    G4cout << "[RunAction] Output: " << fname << G4endl;
#endif
}

void RunAction::EndOfRunAction(const G4Run*) {
#ifndef MUONEXP2_VIS_ONLY
    if (fFile && fFile->IsOpen()) {
        fFile->Write();
        fFile->Close();
        G4cout << "[RunAction] Output written." << G4endl;
    }
#endif
}
