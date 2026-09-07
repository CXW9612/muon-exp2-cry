#include "MuonToMuonPairPhysics.hh"
#include "MyMuonToMuonPairProd.hh"
#include "G4MuPairProduction.hh"
#include "G4ParticleTable.hh"
#include "G4ProcessManager.hh"
#include "G4EmCalculator.hh"

void MuonToMuonPairPhysics::ConstructProcess() {
    auto particleTable = G4ParticleTable::GetParticleTable();

    auto muMinus = particleTable->FindParticle("mu-");
    if (muMinus) {
        G4ProcessManager* pmanager = muMinus->GetProcessManager();
        pmanager->AddDiscreteProcess(new MyMuonToMuonPairProduction());
        pmanager->AddDiscreteProcess(new G4MuPairProduction());
    }

    auto muPlus = particleTable->FindParticle("mu+");
    if (muPlus) {
        G4ProcessManager* pmanager = muPlus->GetProcessManager();
        pmanager->AddDiscreteProcess(new MyMuonToMuonPairProduction());
        pmanager->AddDiscreteProcess(new G4MuPairProduction());
    }
}
