#include "G4MTRunManager.hh"
#include "G4UImanager.hh"
#include "G4VisExecutive.hh"
#include "G4UIExecutive.hh"
#include "G4VisManager.hh"
#include "ActionInitialization.hh"
#include "DetectorConstruction.hh"
#include "PrimaryGeneratorAction.hh"
#include "PhysicsList.hh"
#include "RunAction.hh"
#include "SteppingAction.hh"
#include "MyGlobals.hh"

#include <cstdlib>
#include <iostream>
#include <sstream>

int main(int argc, char** argv) {
    // Parse command line arguments: run_number [spectrum] [target]
    if (argc > 1) {
        runNumber = std::atoi(argv[1]);
        if (runNumber <= 0) {
            G4cerr << "ERROR: Invalid run number '" << argv[1] << "'. Must be a positive integer." << G4endl;
            G4cerr << "Usage: " << argv[0] << " <run_number> [spectrum] [target]" << G4endl;
            G4cerr << "\nSpectrum options: proton, deuteron" << G4endl;
            G4cerr << "Target options: Ra226, Ca48, Gd160, Yb176, Ni64, B11_enriched, Si3N4_N14" << G4endl;
            return 1;
        }
    }
    
    // Override spectrum if provided as command-line argument
    if (argc > 2) {
        G4String cmdSpectrum = argv[2];
        if (cmdSpectrum == "proton" || cmdSpectrum == "deuteron") {
            spectrumType = cmdSpectrum;
            G4cout << "Spectrum overridden from command line: " << spectrumType << G4endl;
        } else {
            G4cerr << "ERROR: Invalid spectrum '" << cmdSpectrum << "'" << G4endl;
            G4cerr << "Valid options: proton, deuteron" << G4endl;
            return 1;
        }
    }
    
    // Override target material if provided as command-line argument
    if (argc > 3) {
        G4String cmdTarget = argv[3];
        if (cmdTarget == "Ra226" || cmdTarget == "Ca48" || cmdTarget == "Gd160" || 
            cmdTarget == "Yb176" || cmdTarget == "Ni64" || 
            cmdTarget == "B11_enriched" || cmdTarget == "Si3N4_N14") {
            targetMaterial = cmdTarget;
            G4cout << "Target material overridden from command line: " << targetMaterial << G4endl;
        } else {
            G4cerr << "ERROR: Invalid target material '" << cmdTarget << "'" << G4endl;
            G4cerr << "Valid options: Ra226, Ca48, Gd160, Yb176, Ni64, B11_enriched, Si3N4_N14" << G4endl;
            return 1;
        }
    }
    
    // Set radioisotope based on target material
    SetRadioisotopeFromTarget();
    
    G4cout << "\n======================================" << G4endl;
    G4cout << "  Radioisotope Production Simulation" << G4endl;
    G4cout << "======================================" << G4endl;
    G4cout << "Run number: " << runNumber << G4endl;
    G4cout << "Spectrum type: " << spectrumType << G4endl;
    G4cout << "Target material: " << targetMaterial << G4endl;
    G4cout << "Scoring isotope: " << radioisotopeToScore << G4endl;
    G4cout << "Target diameter: " << targetDiameter << " mm" << G4endl;
    G4cout << "Target thickness: " << targetThickness << " mm" << G4endl;
    G4cout << "Save spectrum: " << (saveSpectrum ? "enabled" : "disabled") << G4endl;
    G4cout << "Number of particles: " << numParticles << G4endl;
    G4cout << "======================================\n" << G4endl;

    // Create multithreaded run manager
    G4MTRunManager* runManager = new G4MTRunManager();

    // Use all available cores (or override with G4FORCENUMBEROFTHREADS)
    runManager->SetNumberOfThreads(G4Threading::G4GetNumberOfCores());

    runManager->SetVerboseLevel(0);
    runManager->SetUserInitialization(new DetectorConstruction());
    runManager->SetUserInitialization(new PhysicsList());
    runManager->SetUserInitialization(new ActionInitialization());

    // Initialize visualization manager for VRML output
    G4VisManager* visManager = new G4VisExecutive();
    visManager->Initialize();

    G4UImanager* uiManager = G4UImanager::GetUIpointer();
    
    // Set verbosity levels
    uiManager->ApplyCommand("/process/verbose       0");
    uiManager->ApplyCommand("/process/em/verbose    0");
    uiManager->ApplyCommand("/process/had/verbose   0");
    uiManager->ApplyCommand("/process/eLoss/verbose 0");
    uiManager->ApplyCommand("/run/printProgress 100000");
    
    // Initialize the run
    uiManager->ApplyCommand("/run/initialize");
    
    // Set up VRML visualization and export (only if histories <= 1e6)
    std::ostringstream vrmlFilename;
    vrmlFilename << outputDir << targetMaterial << "_" << radioisotopeToScore 
                 << "_run" << runNumber << "_" << numParticles << "p_" 
                 << targetThickness << "mm_geometry.wrl";
    
    if (numParticles <= 1000000) {
        
        // Create VRML file for geometry visualization
        uiManager->ApplyCommand("/vis/open VRML2FILE");
        
        // Draw the full geometry with all daughter volumes
        uiManager->ApplyCommand("/vis/drawVolume");
        uiManager->ApplyCommand("/vis/geometry/set/visibility World 0 false");  // Hide world box
        uiManager->ApplyCommand("/vis/viewer/set/viewpointThetaPhi 45 45");
        uiManager->ApplyCommand("/vis/viewer/set/style surface");
        uiManager->ApplyCommand("/vis/viewer/set/auxiliaryEdge true");
        uiManager->ApplyCommand("/vis/viewer/set/lineSegmentsPerCircle 50");
        
        // Add coordinate axes and trajectories
        uiManager->ApplyCommand("/vis/scene/add/axes 0 0 0 10 mm");
        uiManager->ApplyCommand("/vis/scene/add/trajectories smooth");
        uiManager->ApplyCommand("/vis/modeling/trajectories/create/drawByParticleID");
        uiManager->ApplyCommand("/vis/scene/endOfEventAction accumulate 100");
        
        // Run a few events with visualization for the VRML file
        uiManager->ApplyCommand("/run/beamOn 100");
        
        // Properly close the VRML viewer to prevent additional files
        uiManager->ApplyCommand("/vis/viewer/flush");
        uiManager->ApplyCommand("/vis/disable");
        
        // Rename VRML file to include run info and move to data directory
        std::ostringstream mvCommand;
        mvCommand << "mv g4_00.wrl " << vrmlFilename.str();
        system(mvCommand.str().c_str());
        
        // Clean up any extra VRML files that might have been created
        system("rm -f g4_*.wrl");
        
        G4cout << "\nVRML geometry file: " << vrmlFilename.str() << G4endl;
    } else {
        G4cout << "\nSkipping VRML generation (histories > 1e6)" << G4endl;
    }
    
    // Start the main beam-on simulation
    G4cout << "\nStarting main simulation run..." << G4endl;
    std::ostringstream runString;
    runString << "/run/beamOn " << numParticles;
    uiManager->ApplyCommand(runString.str());

    delete visManager;
    delete runManager;

    return 0;
}
