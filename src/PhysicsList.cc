#include "PhysicsList.hh"
#include <FTFP_BERT.hh>
#include <G4EmStandardPhysics.hh>
#include <G4DecayPhysics.hh>
#include <G4SystemOfUnits.hh>

PhysicsList::PhysicsList() : G4VModularPhysicsList() {
    SetVerboseLevel(0);
    // Register standard EM + decay
    RegisterPhysics(new G4EmStandardPhysics());
    RegisterPhysics(new G4DecayPhysics());
    // FTFP_BERT hadronic physics is registered separately
    // For muon trident, muon nuclear processes are critical.
    // Full hadronic list can be added by replacing with FTFP_BERT
    // in main.cc; this modular setup is the minimal skeleton.
}

PhysicsList::~PhysicsList() {}

void PhysicsList::SetCuts() {
    SetCutsWithDefault();
    defaultCutValue = 0.7 * CLHEP::mm;
    SetCutValue(defaultCutValue, "gamma");
    SetCutValue(defaultCutValue, "e-");
    SetCutValue(defaultCutValue, "e+");
    SetCutValue(defaultCutValue, "proton");
}
