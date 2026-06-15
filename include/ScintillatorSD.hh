#ifndef MUONEXP2_SCINTILLATORSD_HH
#define MUONEXP2_SCINTILLATORSD_HH

#include <G4VSensitiveDetector.hh>
#include "ScintillatorHit.hh"
#include <vector>

class G4Step;
class G4HCofThisEvent;

class ScintillatorSD : public G4VSensitiveDetector {
public:
    ScintillatorSD(const G4String& name, const G4String& hcName);
    virtual ~ScintillatorSD();

    virtual void   Initialize(G4HCofThisEvent* hce) override;
    virtual G4bool ProcessHits(G4Step* step, G4TouchableHistory* history) override;
    virtual void   EndOfEvent(G4HCofThisEvent* hce) override;

private:
    ScintillatorHitsCollection* fHitsCollection = nullptr;
    G4int fHCID = -1;
};

#endif
