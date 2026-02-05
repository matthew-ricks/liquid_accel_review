#include "PhysicsList.hh"
#include "G4DecayPhysics.hh"
#include "G4EmStandardPhysics.hh"
#include "G4HadronPhysicsQGSP_BERT.hh"
#include "G4IonPhysics.hh"

PhysicsList::PhysicsList() : G4VModularPhysicsList() {

    G4DecayPhysics* decayPhysics = new G4DecayPhysics();
    G4EmStandardPhysics* emStandardPhysics = new G4EmStandardPhysics();
    G4HadronPhysicsQGSP_BERT* hadronPhysics = new G4HadronPhysicsQGSP_BERT();
    G4IonPhysics* ionPhysics = new G4IonPhysics();

    // Cet verbosity levels
    decayPhysics->SetVerboseLevel(0);
    emStandardPhysics->SetVerboseLevel(0);
    hadronPhysics->SetVerboseLevel(0);
    ionPhysics->SetVerboseLevel(0);
    
    // Register physics constructors
    RegisterPhysics(decayPhysics);
    RegisterPhysics(emStandardPhysics);
    RegisterPhysics(hadronPhysics);
    RegisterPhysics(ionPhysics);
}

PhysicsList::~PhysicsList() {}

void PhysicsList::SetCuts() {
    // Set the default cut value
    SetCutsWithDefault();
}