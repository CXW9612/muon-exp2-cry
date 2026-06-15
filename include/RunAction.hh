#ifndef MUONEXP2_RUNACTION_HH
#define MUONEXP2_RUNACTION_HH

#include <G4UserRunAction.hh>

class G4Run;

#ifndef MUONEXP2_VIS_ONLY
class TFile;
class TTree;
#endif

class RunAction : public G4UserRunAction {
public:
    RunAction();
    virtual ~RunAction();
    virtual void BeginOfRunAction(const G4Run*) override;
    virtual void EndOfRunAction(const G4Run*) override;

#ifndef MUONEXP2_VIS_ONLY
    TFile* GetFile() const { return fFile; }
    TTree* GetTree() const { return fTree; }
#endif

private:
#ifndef MUONEXP2_VIS_ONLY
    TFile* fFile = nullptr;
    TTree* fTree = nullptr;
#endif
};

#endif
