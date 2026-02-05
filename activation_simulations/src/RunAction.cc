#include "RunAction.hh"
#include "SteppingAction.hh"
#include "PrimaryGeneratorAction.hh"
#include "MyGlobals.hh"
#include "G4Run.hh"
#include "G4Threading.hh"
#include "G4SystemOfUnits.hh"
#include <fstream>
#include <iomanip>
#include <sstream>
#include <mutex>

// Define static members
std::vector<std::string> RunAction::radioisotopeBufferList;
std::mutex RunAction::bufferMutex;

RunAction::RunAction() : G4UserRunAction() {}
RunAction::~RunAction() {}

void RunAction::BeginOfRunAction(const G4Run*) {
    // Initialize histogram on master thread only if spectrum saving is enabled
    if (G4Threading::IsMasterThread() && saveSpectrum) {
        PrimaryGeneratorAction::InitializeHistogram();
        
        // Clear buffers for new run
        std::lock_guard<std::mutex> lock(bufferMutex);
        radioisotopeBufferList.clear();
    } else if (G4Threading::IsMasterThread()) {
        // Clear buffers for new run even if not saving spectrum
        std::lock_guard<std::mutex> lock(bufferMutex);
        radioisotopeBufferList.clear();
    }
}

void RunAction::EndOfRunAction(const G4Run* run) {
    if (!steppingAction && !G4Threading::IsMasterThread()) return;

    if (steppingAction) {
        // Worker thread adds its buffer
        std::lock_guard<std::mutex> lock(bufferMutex);
        std::string csvOutput = steppingAction->GetCSVOutput();
        if (!csvOutput.empty()) {
            radioisotopeBufferList.push_back(csvOutput);
        }
        G4cout << "Thread " << G4Threading::G4GetThreadId() 
               << " recorded " << steppingAction->GetRadioisotopeEvents().size() 
               << " isotope production events." << G4endl;
    }

    // Master writes all output files at the very end
    if (G4Threading::IsMasterThread()) {
        G4cout << "\n=== Run Complete ===" << G4endl;
        G4cout << "Total events: " << run->GetNumberOfEvent() << G4endl;
        
        WriteRadioisotopeCSV();
        
        // Only write spectrum if enabled
        if (saveSpectrum) {
            WriteProtonHistogram();
        } else {
            G4cout << "Proton spectrum saving disabled (saveSpectrum = false)" << G4endl;
        }
        
        G4cout << "\nOutput files written to: " << outputDir << G4endl;
    }
}

void RunAction::SetSteppingAction(SteppingAction* stepper) {
    steppingAction = stepper;
}

std::string RunAction::GetOutputFileBase() const {
    std::ostringstream oss;
    oss << outputDir << spectrumType << "_" << targetMaterial << "_" << radioisotopeToScore 
        << "_run" << runNumber << "_" << numParticles << "p_" 
        << targetThickness << "mm";
    return oss.str();
}

void RunAction::WriteRadioisotopeCSV() {
    std::string filename = GetOutputFileBase() + "_production.csv";
    
    std::ofstream out(filename);
    if (!out.is_open()) {
        G4cerr << "ERROR: Could not open file " << filename << G4endl;
        return;
    }
    
    // Write header
    out << "x_mm,y_mm,z_mm,energy_MeV,time_ns,eventID,particle,process\n";
    
    // Write all buffered data
    G4int totalEvents = 0;
    for (const auto& buf : radioisotopeBufferList) {
        out << buf;
        // Count lines (events)
        for (char c : buf) {
            if (c == '\n') totalEvents++;
        }
    }
    
    out.close();
    G4cout << "Isotope production file: " << filename << G4endl;
    G4cout << "  Total isotopes produced: " << totalEvents << G4endl;
}

void RunAction::WriteProtonHistogram() {
    std::string filename = GetOutputFileBase() + "_proton_spectrum.csv";
    
    std::ofstream out(filename);
    if (!out.is_open()) {
        G4cerr << "ERROR: Could not open file " << filename << G4endl;
        return;
    }
    
    // Get histogram data
    const auto& histogram = PrimaryGeneratorAction::GetEnergyHistogram();
    const auto& binEdges = PrimaryGeneratorAction::GetEnergyBinEdges();
    
    if (histogram.empty() || binEdges.empty()) {
        G4cerr << "WARNING: Energy histogram is empty" << G4endl;
        out << "bin_center_MeV,counts\n";
        out.close();
        return;
    }
    
    // Write header
    out << "bin_center_MeV,counts\n";
    
    // Write histogram data
    for (size_t i = 0; i < histogram.size(); ++i) {
        G4double binCenter = (binEdges[i] + binEdges[i+1]) / 2.0;
        out << std::fixed << std::setprecision(6) 
            << binCenter << "," << histogram[i] << "\n";
    }
    
    out.close();
    G4cout << "Proton spectrum histogram: " << filename << G4endl;
}