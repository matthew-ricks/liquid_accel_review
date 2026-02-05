#include "ActionInitialization.hh"
#include "PrimaryGeneratorAction.hh"
#include "RunAction.hh"
#include "SteppingAction.hh"

ActionInitialization::ActionInitialization() {}
ActionInitialization::~ActionInitialization() {}

void ActionInitialization::BuildForMaster() const {
    auto runAction = new RunAction();
    SetUserAction(runAction);

}

void ActionInitialization::Build() const {
    auto runAction = new RunAction();
    auto stepper = new SteppingAction(runAction);
    runAction->SetSteppingAction(stepper);

    SetUserAction(runAction);
    SetUserAction(new PrimaryGeneratorAction());
    SetUserAction(stepper);
}