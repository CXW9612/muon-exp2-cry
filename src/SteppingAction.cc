#include "SteppingAction.hh"
#include <G4Step.hh>
#include <G4Track.hh>
#include <G4StepPoint.hh>
#include <G4SystemOfUnits.hh>
#include <iostream>
#include <iomanip>

#include "ConfigManager.hh"

#ifndef MUONEXP2_VIS_ONLY
#include <G4VProcess.hh>
std::vector<int>    SteppingAction::step_trackID;
std::vector<int>    SteppingAction::step_parentID;
std::vector<int>    SteppingAction::step_pdg;
std::vector<int>    SteppingAction::step_number;
std::vector<double> SteppingAction::step_x, SteppingAction::step_y, SteppingAction::step_z;
std::vector<double> SteppingAction::step_time;
std::vector<double> SteppingAction::step_ke;
std::vector<double> SteppingAction::step_edep;
std::vector<double> SteppingAction::step_length;
std::vector<int>    SteppingAction::step_copyNo;

void SteppingAction::ClearStepData() {
    step_trackID.clear();
    step_parentID.clear();
    step_pdg.clear();
    step_number.clear();
    step_x.clear(); step_y.clear(); step_z.clear();
    step_time.clear();
    step_ke.clear();
    step_edep.clear();
    step_length.clear();
    step_copyNo.clear();
}
#endif

SteppingAction::SteppingAction() {}
SteppingAction::~SteppingAction() {}

void SteppingAction::UserSteppingAction(const G4Step* step) {
#ifndef MUONEXP2_VIS_ONLY
    auto track = step->GetTrack();
    if (!track) return;

    auto prePoint  = step->GetPreStepPoint();
    auto postPoint = step->GetPostStepPoint();
    if (!prePoint || !postPoint) return;

    G4ThreeVector pos = prePoint->GetPosition();

    step_trackID.push_back(track->GetTrackID());
    step_parentID.push_back(track->GetParentID());
    step_pdg.push_back(track->GetParticleDefinition()->GetPDGEncoding());
    step_number.push_back(track->GetCurrentStepNumber());
    step_x.push_back(pos.x() / mm);
    step_y.push_back(pos.y() / mm);
    step_z.push_back(pos.z() / mm);
    step_time.push_back(prePoint->GetGlobalTime() / ns);
    step_ke.push_back(prePoint->GetKineticEnergy() / MeV);
    step_edep.push_back(step->GetTotalEnergyDeposit() / MeV);
    step_length.push_back(step->GetStepLength() / mm);
    step_copyNo.push_back(prePoint->GetPhysicalVolume()
                          ? prePoint->GetPhysicalVolume()->GetCopyNo() : -1);

    // Log every step to terminal (only when verbose > 0)
    if (fConfig.Simulation().verboseLevel > 0) {
        auto pdg = track->GetParticleDefinition()->GetPDGEncoding();
        auto proc = postPoint->GetProcessDefinedStep();
        const char* procName = proc ? proc->GetProcessName().c_str() : "none";
        std::cout << "Step " << track->GetCurrentStepNumber()
                  << " track=" << track->GetTrackID()
                  << " pdg=" << pdg
                  << " ke=" << std::fixed << std::setprecision(3) << (prePoint->GetKineticEnergy()/MeV) << " MeV"
                  << " edep=" << std::scientific << std::setprecision(2) << (step->GetTotalEnergyDeposit()/MeV) << " MeV"
                  << " len=" << std::fixed << std::setprecision(3) << (step->GetStepLength()/mm) << " mm"
                  << " pos=(" << std::fixed << std::setprecision(1) << (pos.x()/mm)
                  << "," << pos.y()/mm << "," << pos.z()/mm << ")"
                  << " vol=" << (prePoint->GetPhysicalVolume() ? prePoint->GetPhysicalVolume()->GetName() : "?")
                  << " proc=" << procName
                  << std::endl;
    }
#else
    (void)step;
#endif
}
