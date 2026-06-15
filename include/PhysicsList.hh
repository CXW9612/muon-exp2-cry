#ifndef MUONEXP2_PHYSICSLIST_HH
#define MUONEXP2_PHYSICSLIST_HH

#include <G4VModularPhysicsList.hh>

class PhysicsList : public G4VModularPhysicsList {
public:
    PhysicsList();
    virtual ~PhysicsList();
    virtual void SetCuts() override;
};

#endif
