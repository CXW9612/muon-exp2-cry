#ifndef MUONEXP2_SCINTILLATORHIT_HH
#define MUONEXP2_SCINTILLATORHIT_HH

#include <G4VHit.hh>
#include <G4THitsCollection.hh>
#include <G4Allocator.hh>
#include <G4ThreeVector.hh>

class ScintillatorHit : public G4VHit {
public:
    ScintillatorHit();
    virtual ~ScintillatorHit();

    inline void* operator new(size_t);
    inline void  operator delete(void*);

    void Reset();

    // Setters
    void SetEdep(G4double e)          { fEdep = e; }
    void AddEdep(G4double e)          { fEdep += e; }
    void SetPos(G4ThreeVector p)      { fPos = p; }
    void SetTime(G4double t)          { fTime = t; }
    void SetCopyNo(G4int cn)          { fCopyNo = cn; }
    void SetTrackID(G4int id)         { fTrackID = id; }
    void SetPDG(G4int pdg)            { fPDG = pdg; }
    void SetParentID(G4int pid)       { fParentID = pid; }

    // Getters
    G4double      GetEdep()     const { return fEdep; }
    G4ThreeVector GetPos()      const { return fPos; }
    G4double      GetTime()     const { return fTime; }
    G4int         GetCopyNo()   const { return fCopyNo; }
    G4int         GetTrackID()  const { return fTrackID; }
    G4int         GetPDG()      const { return fPDG; }
    G4int         GetParentID() const { return fParentID; }

private:
    G4double      fEdep;
    G4ThreeVector fPos;
    G4double      fTime;
    G4int         fCopyNo;
    G4int         fTrackID;
    G4int         fPDG;
    G4int         fParentID;
};

typedef G4THitsCollection<ScintillatorHit> ScintillatorHitsCollection;

extern G4ThreadLocal G4Allocator<ScintillatorHit>* ScintillatorHitAllocator;

inline void* ScintillatorHit::operator new(size_t) {
    if (!ScintillatorHitAllocator) ScintillatorHitAllocator = new G4Allocator<ScintillatorHit>;
    return (void*)ScintillatorHitAllocator->MallocSingle();
}

inline void ScintillatorHit::operator delete(void* hit) {
    ScintillatorHitAllocator->FreeSingle((ScintillatorHit*)hit);
}

#endif
