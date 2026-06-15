#include "ScintillatorSD.hh"
#include "ScintillatorHit.hh"

#include <G4Step.hh>
#include <G4TouchableHistory.hh>
#include <G4Track.hh>
#include <G4StepPoint.hh>
#include <G4SystemOfUnits.hh>
#include <G4SDManager.hh>
#include <G4ios.hh>

ScintillatorSD::ScintillatorSD(const G4String& name, const G4String& hcName)
    : G4VSensitiveDetector(name), fHitsCollection(nullptr), fHCID(-1)
{
    collectionName.insert(hcName);
}

ScintillatorSD::~ScintillatorSD() {}

void ScintillatorSD::Initialize(G4HCofThisEvent* hce) {
    fHitsCollection = new ScintillatorHitsCollection(SensitiveDetectorName, collectionName[0]);
    if (fHCID < 0) {
        fHCID = G4SDManager::GetSDMpointer()->GetCollectionID(collectionName[0]);
    }
    hce->AddHitsCollection(fHCID, fHitsCollection);
}

G4bool ScintillatorSD::ProcessHits(G4Step* step, G4TouchableHistory*) {
    auto edep = step->GetTotalEnergyDeposit();
    if (edep <= 0) return false;

    auto touchable = step->GetPreStepPoint()->GetTouchable();
    auto pos  = touchable->GetTranslation();   // strip center (world coords)
    auto time = step->GetPreStepPoint()->GetGlobalTime();
    auto copyNo = touchable->GetCopyNumber();

    // Adjust Z from strip center to triangle base face
    // Row1 (apex up): base at bottom (z - height/2)
    // Row2 (apex down): base at top (z + height/2)
    constexpr double halfH = 5.0 * mm;  // G4Trd half-height
    int idx;
    if (copyNo >= 10000) idx = (copyNo % 10000) - 1;
    else                 idx = (copyNo % 1000)  - 1;
    double zBase = pos.z() + ((idx % 2 == 0) ? -halfH : halfH);
    pos.setZ(zBase);

    // Mark non-measured coordinate as -999
    // X strip: only X meaningful, Y = -999
    // Y strip: only Y meaningful, X = -999
    if (copyNo >= 10000) pos.setX(-999.0);
    else                 pos.setY(-999.0);

    auto track  = step->GetTrack();
    auto trackID = track->GetTrackID();
    auto pdg     = track->GetParticleDefinition()->GetPDGEncoding();
    auto parentID = track->GetParentID();

    // Check if hit already exists for this copyNo in this event
    for (size_t i = 0; i < fHitsCollection->entries(); i++) {
        auto hit = (*fHitsCollection)[i];
        if (hit->GetCopyNo() == copyNo) {
            hit->AddEdep(edep);
            // Energy-weighted position update
            auto oldE = hit->GetEdep() - edep;
            auto newPos = (hit->GetPos() * oldE + pos * edep) * (1.0 / hit->GetEdep());
            hit->SetPos(newPos);
            if (time < hit->GetTime()) hit->SetTime(time);
            return true;
        }
    }

    auto hit = new ScintillatorHit();
    hit->SetEdep(edep);
    hit->SetPos(pos);
    hit->SetTime(time);
    hit->SetCopyNo(copyNo);
    hit->SetTrackID(trackID);
    hit->SetPDG(pdg);
    hit->SetParentID(parentID);
    fHitsCollection->insert(hit);
    return true;
}

void ScintillatorSD::EndOfEvent(G4HCofThisEvent*) {}
