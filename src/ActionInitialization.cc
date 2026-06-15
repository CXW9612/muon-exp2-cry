#include "ActionInitialization.hh"
#include "PrimaryGeneratorAction.hh"
#include "RunAction.hh"
#include "EventAction.hh"
#include "SteppingAction.hh"

ActionInitialization::ActionInitialization() {}
ActionInitialization::~ActionInitialization() {}

void ActionInitialization::Build() const {
    auto ra = new RunAction();
    SetUserAction(new PrimaryGeneratorAction());
    SetUserAction(ra);

    auto ea = new EventAction();
    ea->SetRunAction(ra);
    SetUserAction(ea);

    SetUserAction(new SteppingAction());
}

void ActionInitialization::BuildForMaster() const {
    SetUserAction(new RunAction());
}
