#ifndef MUONEXP2_CRYPRIMARYGENERATOR_HH
#define MUONEXP2_CRYPRIMARYGENERATOR_HH

#include "G4VUserPrimaryGeneratorAction.hh"
#include "G4ParticleGun.hh"
#include "CRYSetup.h"
#include "CRYGenerator.h"
#include "CRYParticle.h"
#include "RNGWrapper.hh"

#include <vector>
#include <string>

class CRYPrimaryGenerator : public G4VUserPrimaryGeneratorAction {
public:
    CRYPrimaryGenerator(const std::string& setupString, double zOffset = 2.0);
    ~CRYPrimaryGenerator() override;

    void GeneratePrimaries(G4Event* anEvent) override;

private:
    G4ParticleGun* fParticleGun;
    CRYGenerator*  fCRYGenerator;
    std::vector<CRYParticle*>* fVect;
    G4ParticleTable* fParticleTable;
    bool fInitialized;
    double fZOffset;
};

#endif
