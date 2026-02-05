#ifndef RUNACTION_HH
#define RUNACTION_HH

#include "G4UserRunAction.hh"
#include "globals.hh"
#include <vector>
#include <string>
#include <mutex>

class G4Run;
class SteppingAction;

class RunAction : public G4UserRunAction {
public:
    RunAction();
    virtual ~RunAction();

    virtual void BeginOfRunAction(const G4Run*);
    virtual void EndOfRunAction(const G4Run*);

    void SetSteppingAction(SteppingAction* stepper);

private:
    SteppingAction* steppingAction = nullptr;

    // Thread-safe buffers for collecting data from worker threads
    static std::vector<std::string> radioisotopeBufferList;
    static std::mutex bufferMutex;
    
    // Write output files
    void WriteRadioisotopeCSV();
    void WriteProtonHistogram();
    
    // Generate output filename base
    std::string GetOutputFileBase() const;
};

#endif