#include "SteppingAction.hh"
#include "RunAction.hh"
#include "MyGlobals.hh"
#include "G4Step.hh"
#include "G4Track.hh"
#include "G4RunManager.hh"
#include "G4SystemOfUnits.hh"
#include "G4VProcess.hh"
#include <set>
#include <sstream>
#include <iomanip>

SteppingAction::SteppingAction(RunAction* runAction)
    : G4UserSteppingAction(), fRunAction(runAction) {}

SteppingAction::~SteppingAction() {}

void SteppingAction::UserSteppingAction(const G4Step* step) {
    const G4Track* track = step->GetTrack();
    
    // Get particle information
    G4String particleName = track->GetDefinition()->GetParticleName();
    G4int trackID = track->GetTrackID();
    G4int atomicNumber = track->GetDefinition()->GetAtomicNumber();
    
    // Score all isotopes (nuclei with Z > 1) and their excited states
    // This includes all nuclei heavier than hydrogen
    bool isIsotope = (atomicNumber > 1);
    
    // Exclude target material isotopes from scoring
    bool isTargetMaterial = false;
    if (targetMaterial == "Ra226" && particleName == "Ra226") {
        isTargetMaterial = true;
    } else if (targetMaterial == "Ca48" && particleName == "Ca48") {
        isTargetMaterial = true;
    } else if (targetMaterial == "Gd160" && particleName == "Gd160") {
        isTargetMaterial = true;
    } else if (targetMaterial == "Yb176" && particleName == "Yb176") {
        isTargetMaterial = true;
    } else if (targetMaterial == "Ni64" && particleName == "Ni64") {
        isTargetMaterial = true;
    }
    
    // If this is an isotope, not target material, and we haven't counted it yet
    if (isIsotope && !isTargetMaterial && fCountedTrackIDs.find(trackID) == fCountedTrackIDs.end()) {
        // Mark as counted
        fCountedTrackIDs.insert(trackID);
        
        // Get position and other info at creation
        G4ThreeVector pos = track->GetVertexPosition();
        G4double energy = track->GetVertexKineticEnergy();
        G4double time = track->GetGlobalTime();
        G4int eventID = G4RunManager::GetRunManager()->GetCurrentEvent()->GetEventID();
        
        // Get the creator process name
        G4String processName = "unknown";
        const G4VProcess* creatorProcess = track->GetCreatorProcess();
        if (creatorProcess) {
            processName = creatorProcess->GetProcessName();
        }
        
        // Store the event
        RadioisotopeEvent evt;
        evt.x = pos.x() / mm;
        evt.y = pos.y() / mm;
        evt.z = pos.z() / mm;
        evt.energy = energy / MeV;
        evt.time = time / ns;
        evt.eventID = eventID;
        evt.particleName = particleName;
        evt.processName = processName;
        
        fRadioisotopeEvents.push_back(evt);
    }
}

std::string SteppingAction::GetCSVOutput() const {
    std::ostringstream oss;
    
    for (const auto& evt : fRadioisotopeEvents) {
        oss << std::fixed << std::setprecision(6)
            << evt.x << "," 
            << evt.y << "," 
            << evt.z << ","
            << evt.energy << ","
            << evt.time << ","
            << evt.eventID << ","
            << evt.particleName << ","
            << evt.processName << "\n";
    }
    
    return oss.str();
}