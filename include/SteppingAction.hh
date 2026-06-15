#ifndef MUONEXP2_STEPPINGACTION_HH
#define MUONEXP2_STEPPINGACTION_HH

#include <G4UserSteppingAction.hh>

#ifndef MUONEXP2_VIS_ONLY
#include <vector>
#endif

class SteppingAction : public G4UserSteppingAction {
public:
    SteppingAction();
    virtual ~SteppingAction();
    virtual void UserSteppingAction(const G4Step*) override;

#ifndef MUONEXP2_VIS_ONLY
    // Per-step data vectors (cleared each event)
    static std::vector<int>    step_trackID;
    static std::vector<int>    step_parentID;
    static std::vector<int>    step_pdg;
    static std::vector<int>    step_number;
    static std::vector<double> step_x, step_y, step_z;    // mm
    static std::vector<double> step_time;                   // ns
    static std::vector<double> step_ke;                     // MeV
    static std::vector<double> step_edep;                   // MeV
    static std::vector<double> step_length;                 // mm
    static std::vector<int>    step_copyNo;

    static void ClearStepData();
#endif
};

#endif
