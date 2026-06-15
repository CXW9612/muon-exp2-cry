#ifndef MUONEXP2_PRIMARYGENERATORACTION_HH
#define MUONEXP2_PRIMARYGENERATORACTION_HH

#include <G4VUserPrimaryGeneratorAction.hh>
#include <G4ParticleGun.hh>
#include <string>

class CRYPrimaryGenerator;

class PrimaryGeneratorAction : public G4VUserPrimaryGeneratorAction {
public:
    PrimaryGeneratorAction();
    virtual ~PrimaryGeneratorAction();
    virtual void GeneratePrimaries(G4Event* event) override;

private:
    G4ParticleGun* fParticleGun;
    CRYPrimaryGenerator* fCRYGenerator;
    std::string fMode;  // "gun" or "cry"
};

#endif
