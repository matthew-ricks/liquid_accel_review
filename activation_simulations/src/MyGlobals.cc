#include "MyGlobals.hh"
#include "G4SystemOfUnits.hh"

// ============================================================================
// SPECTRUM SELECTION - CHANGE THIS TO SELECT YOUR SPECTRUM
// ============================================================================
// Options: "proton", "deuteron"
G4String spectrumType = "proton";

// ============================================================================
// TARGET MATERIAL SELECTION - CHANGE THIS TO SELECT YOUR TARGET
// ============================================================================
// Options: "Ra226", "Ca48", "Gd160", "Yb176", "Ni64", "B11_enriched", "Si3N4_N14"
G4String targetMaterial = "Ra226";

// ============================================================================
// RADIOISOTOPE TO SCORE (set automatically based on target material)
// ============================================================================
G4String radioisotopeToScore = "Ac225";

// ============================================================================
// TARGET PARAMETERS
// ============================================================================
// Fixed target diameter for point source beam with gaussian divergence
G4double targetDiameter = 50.0;  // mm
G4double targetThickness = 10.000;  // mm

// ============================================================================
// SIMULATION PARAMETERS
// ============================================================================
G4int runNumber = 1;       // Run number for this simulation
G4int numParticles = 1e5;  // Total number of histories
G4bool saveSpectrum = false; // Disable spectrum saving by default

// ============================================================================
// OUTPUT DIRECTORY
// ============================================================================
G4String outputDir = "../data/";

// ============================================================================
// Helper function to set radioisotope based on target material
// ============================================================================
void SetRadioisotopeFromTarget() {
    if (targetMaterial == "Ra226") {
        radioisotopeToScore = "Ac225";
    } else if (targetMaterial == "Ca48") {
        radioisotopeToScore = "Sc47";
    } else if (targetMaterial == "Gd160") {
        radioisotopeToScore = "Tb161";
    } else if (targetMaterial == "Yb176") {
        radioisotopeToScore = "Lu177";
    } else if (targetMaterial == "Ni64") {
        radioisotopeToScore = "Cu64";
    } else if (targetMaterial == "B11_enriched" || targetMaterial == "Si3N4_N14") {
        radioisotopeToScore = "C11";
    } else {
        G4cout << "WARNING: Unknown target material '" << targetMaterial 
               << "', defaulting to Ac225" << G4endl;
        radioisotopeToScore = "Ac225";
    }
    G4cout << "Target material: " << targetMaterial << G4endl;
    G4cout << "Scoring radioisotope: " << radioisotopeToScore << G4endl;
}