#ifndef STEPPINGACTION_HH
#define STEPPINGACTION_HH

#include "G4UserSteppingAction.hh"
#include "globals.hh"
#include <set>
#include <sstream>
#include <string>
#include <vector>
#include <mutex>

class G4Step;
class RunAction;

// Structure to store radioisotope production events
struct RadioisotopeEvent {
    G4double x, y, z;           // Position (mm)
    G4double energy;            // Proton energy at production (MeV)
    G4double time;              // Global time (ns)
    G4int eventID;              // Event ID
    G4String particleName;      // Produced particle name
    G4String processName;       // Production process
};

class SteppingAction : public G4UserSteppingAction {
public:
    SteppingAction(RunAction* runAction);
    virtual ~SteppingAction();

    virtual void UserSteppingAction(const G4Step* step);
    
    // Get buffered radioisotope events
    const std::vector<RadioisotopeEvent>& GetRadioisotopeEvents() const { return fRadioisotopeEvents; }
    
    // Get CSV format output
    std::string GetCSVOutput() const;

private:
    RunAction* fRunAction;
    std::vector<RadioisotopeEvent> fRadioisotopeEvents;
    
    // Track which particles we've already counted (to avoid double counting)
    std::set<G4int> fCountedTrackIDs;
};

#endif