#ifndef MUONEXP2_EVENTACTION_HH
#define MUONEXP2_EVENTACTION_HH

#include <G4UserEventAction.hh>

class EventAction : public G4UserEventAction {
public:
    EventAction();
    virtual ~EventAction();
    virtual void BeginOfEventAction(const G4Event*) override;
    virtual void EndOfEventAction(const G4Event*) override;

    void SetRunAction(class RunAction* ra) { fRunAction = ra; }

private:
    RunAction* fRunAction = nullptr;
};

#endif
