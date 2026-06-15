#include "ConfigManager.hh"
#include "DetectorConstruction.hh"
#include "ActionInitialization.hh"

#include <G4RunManager.hh>
#include <G4UImanager.hh>
#include <G4VisExecutive.hh>
#include <G4UIExecutive.hh>

#include <FTFP_BERT.hh>
#include <G4PhysListFactory.hh>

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

    // ── Run manager ──
    auto runManager = new G4RunManager;

    // Detector
    runManager->SetUserInitialization(new DetectorConstruction);

    // Physics: use FTFP_BERT for full hadronic physics
    auto physList = new FTFP_BERT(0);
    runManager->SetUserInitialization(physList);

    // Actions
    runManager->SetUserInitialization(new ActionInitialization);

    // Initialize
    runManager->Initialize();

    auto sim = fConfig.Simulation();

    // ── Interactive or batch ──
    if (sim.interactive_mode) {
        auto visManager = new G4VisExecutive;
        visManager->SetVerboseLevel(0);
        visManager->Initialize();

        auto uiManager = G4UImanager::GetUIpointer();
        auto ui = new G4UIExecutive(argc, argv);
        uiManager->ApplyCommand("/control/execute macros/init_vis.mac");
        ui->SessionStart();

        delete ui;
        delete visManager;
    } else if (argc > 2) {
        // Extra macro file for visualization (e.g., VRML2FILE)
        auto visManager = new G4VisExecutive;
        visManager->SetVerboseLevel(0);
        visManager->Initialize();

        std::string macroPath = argv[2];
        G4cout << "[main] Executing macro: " << macroPath << G4endl;
        auto uiManager = G4UImanager::GetUIpointer();
        uiManager->ApplyCommand("/control/execute " + macroPath);

        delete visManager;
    } else {
        // Batch mode
        G4cout << "[main] Batch mode: " << sim.numberOfEvents << " events" << G4endl;
        runManager->BeamOn(sim.numberOfEvents);
    }

    delete runManager;
    return 0;
}
