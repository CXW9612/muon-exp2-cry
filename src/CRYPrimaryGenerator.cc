#include "CRYPrimaryGenerator.hh"
#include "G4Event.hh"
#include "G4SystemOfUnits.hh"
#include "G4ParticleTable.hh"
#include "CRYUtils.h"
#include "Randomize.hh"
#include <iostream>

CRYPrimaryGenerator::CRYPrimaryGenerator(const std::string& setupString, double zOffset)
    : fInitialized(false)
    , fZOffset(zOffset)
{
    fParticleGun = new G4ParticleGun();
    fParticleTable = G4ParticleTable::GetParticleTable();
    fVect = new std::vector<CRYParticle*>;

    if (setupString.empty()) {
        G4cerr << "[CRYPrimaryGenerator] Empty setup string!" << G4endl;
        return;
    }

    CRYSetup* setup = new CRYSetup(setupString, CRY_DATA);
    fCRYGenerator = new CRYGenerator(setup);

    RNGWrapper<CLHEP::HepRandomEngine>::set(
        CLHEP::HepRandom::getTheEngine(),
        &CLHEP::HepRandomEngine::flat);
    setup->setRandomFunction(RNGWrapper<CLHEP::HepRandomEngine>::rng);

    fInitialized = true;
    G4cout << "[CRYPrimaryGenerator] Initialized with CRY" << G4endl;
}

CRYPrimaryGenerator::~CRYPrimaryGenerator()
{
    delete fParticleGun;
    delete fVect;
}

void CRYPrimaryGenerator::GeneratePrimaries(G4Event* anEvent)
{
    if (!fInitialized) {
        G4Exception("CRYPrimaryGenerator", "NotInit",
                    RunMustBeAborted, "CRY not initialized");
    }

    fVect->clear();
    fCRYGenerator->genEvent(fVect);

    G4cout << "[CRY] genEvent produced " << fVect->size() << " particles" << G4endl;
    int n_fired = 0;

    for (auto* cryP : *fVect) {
        int pdgId = cryP->PDGid();

        // Accept any CRY particle (muon, electron, proton, etc.)
        G4cout << "[CRY] particle PDG=" << pdgId
               << " ke=" << cryP->ke() << " MeV"
               << " pos=(" << cryP->x() << "," << cryP->y() << "," << cryP->z()+2.0 << ") m"
               << " dir=(" << cryP->u() << "," << cryP->v() << "," << cryP->w() << ")" << G4endl;

        double ke_MeV = cryP->ke();
        double x_m   = cryP->x();
        double y_m   = cryP->y();
        double z_m   = cryP->z();
        double u     = cryP->u();
        double v     = cryP->v();
        double w     = cryP->w();

        // CRY generates particles on a plane at z=0 (ground level).
        // Move them up 2m so they come from above the detector.
        fParticleGun->SetParticleDefinition(
            fParticleTable->FindParticle(pdgId));
        fParticleGun->SetParticleEnergy(ke_MeV * MeV);
        fParticleGun->SetParticlePosition(
            G4ThreeVector(x_m * m, y_m * m, (z_m + fZOffset) * m));
        fParticleGun->SetParticleMomentumDirection(
            G4ThreeVector(u, v, w));
        fParticleGun->SetParticleTime(cryP->t());
        fParticleGun->GeneratePrimaryVertex(anEvent);
        n_fired++;

        delete cryP;
    }
    G4cout << "[CRY] fired " << n_fired << " muons into detector" << G4endl;
}
