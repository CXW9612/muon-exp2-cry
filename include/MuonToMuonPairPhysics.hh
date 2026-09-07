// MuonToMuonPairPhysics.hh
#include "G4VPhysicsConstructor.hh"

class MuonToMuonPairPhysics : public G4VPhysicsConstructor {
public:
    MuonToMuonPairPhysics() : G4VPhysicsConstructor("MuonToMuonPairPhysics") {}
    virtual ~MuonToMuonPairPhysics() {}

    virtual void ConstructParticle() override {}
    virtual void ConstructProcess() override;
};
