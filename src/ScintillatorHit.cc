#include "ScintillatorHit.hh"

G4ThreadLocal G4Allocator<ScintillatorHit>* ScintillatorHitAllocator = nullptr;

ScintillatorHit::ScintillatorHit() : fEdep(0), fTime(0), fCopyNo(-1), fTrackID(-1), fPDG(0), fParentID(-1) {}
ScintillatorHit::~ScintillatorHit() {}

void ScintillatorHit::Reset() {
    fEdep = 0; fTime = 0; fCopyNo = -1;
    fTrackID = -1; fPDG = 0; fParentID = -1;
}
