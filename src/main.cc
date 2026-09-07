#include "ConfigManager.hh"
#include "DetectorConstruction.hh"
#include "ActionInitialization.hh"

#include <G4RunManager.hh>
#include <G4UImanager.hh>
#include <G4VisExecutive.hh>
#include <G4UIExecutive.hh>

#include <FTFP_BERT.hh>
#include <G4PhysListFactory.hh>
#include "MuonToMuonPairPhysics.hh"
#include <G4GenericBiasingPhysics.hh>

#include <iostream>

int main(int argc, char** argv) {
    // ── Load config ──
    std::string configPath = "macros/run.json";
    if (argc > 1) configPath = argv[1];

    if (!fConfig.LoadConfig(configPath)) {
        std::cerr << "Failed to load config: " << configPath << std::endl;
        std::cerr << "Usage: " << argv[0] << " [config.json]" << std::endl;
        return 1;
    }

    auto sim = fConfig.Simulation();

    // ── Run manager ──
    auto runManager = new G4RunManager;

    // Detector
    runManager->SetUserInitialization(new DetectorConstruction);

    // Physics: use FTFP_BERT for full hadronic physics
    auto physList = new FTFP_BERT(0);

    // Optional: muon pair production processes (trident + e+e-)
    if (fConfig.Physics().enable_trident) {
        physList->RegisterPhysics(new MuonToMuonPairPhysics);
        G4cout << "[main] Muon pair production (trident + e+e-) enabled" << G4endl;

        // Biasing: force trident process
        if (fConfig.Physics().bias_enabled) {
            auto* biasingPhysics = new G4GenericBiasingPhysics();
            biasingPhysics->Bias("mu-", {"muToMuonPairProd"});
            biasingPhysics->Bias("mu+", {"muToMuonPairProd"});
            physList->RegisterPhysics(biasingPhysics);
            G4cout << "[main] Trident biasing enabled (factor=1e100)" << G4endl;
        }
    }

    runManager->SetUserInitialization(physList);

    // Actions
    runManager->SetUserInitialization(new ActionInitialization);

    // ── Visualization ──
    // Must be created before Initialize() so Geant4 knows the vis backend
    G4VisExecutive* visManager = nullptr;
    if (sim.interactive_mode || argc > 2) {
        visManager = new G4VisExecutive;
        visManager->SetVerboseLevel(0);
        visManager->Initialize();
    }

    // Initialize
    runManager->Initialize();

    auto uiManager = G4UImanager::GetUIpointer();

    // ── Interactive or batch ──
    if (sim.interactive_mode) {
        auto ui = new G4UIExecutive(argc, argv);
        uiManager->ApplyCommand("/control/execute macros/init_vis.mac");
        ui->SessionStart();
        delete ui;
    } else if (argc > 2) {
        // Extra macro file for visualization (e.g., VRML2FILE)
        std::string macroPath = argv[2];
        G4cout << "[main] Executing macro: " << macroPath << G4endl;
        uiManager->ApplyCommand("/control/execute " + macroPath);
    } else {
        // Batch mode
        uiManager->ApplyCommand("/vis/disable");
        G4cout << "[main] Batch mode: " << sim.numberOfEvents << " events" << G4endl;
        runManager->BeamOn(sim.numberOfEvents);
    }

    delete visManager;
    delete runManager;
    return 0;
}
