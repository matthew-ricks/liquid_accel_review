#ifndef MYGLOBALS_HH
#define MYGLOBALS_HH

#include "globals.hh"
#include <string>

// ============================================================================
// SPECTRUM SELECTION
// ============================================================================
// Select one of the following spectra:
//   "proton"   -> Proton spectrum from Curry et al. (E_L=74 MeV, 1.17e21 W/cm^2, H target)
//   "deuteron" -> Deuteron spectrum from Treffert et al. (E_L=76 MeV, 1.2e21 W/cm^2, D2 target)
// ============================================================================
extern G4String spectrumType;

// ============================================================================
// TARGET MATERIAL SELECTION
// ============================================================================
// Select one of the following target materials:
//   "Ra226"             -> Produces Ac225 via Ra226(p,2n)Ac225 (proton irradiation)
//   "Ca48"              -> Produces Sc47 via Ca48(p,2n)Sc47 (proton irradiation)
//   "Gd160"             -> Produces Tb161 via Gd160(d,n)Tb161 (deuteron irradiation)
//   "Yb176"             -> Produces Lu177g via Yb176(d,x)Lu177g (deuteron irradiation)
//   "Ni64"              -> Produces Cu64 via proton irradiation  
//   "B11_enriched"      -> Produces C11 via B11(p,n)C11 (enriched B11 - 100%)
//   "Si3N4_N14"         -> Produces C11 via N14(p,alpha)C11 (Si3N4 with enriched N14)
// ============================================================================
extern G4String targetMaterial;

// ============================================================================
// RADIOISOTOPE TO SCORE (automatically set based on target material)
// ============================================================================
//   "Ac225" for Ra226 target
//   "Sc47"  for Ca48 target
//   "Tb161" for Gd160 target
//   "Lu177" for Yb176 target
//   "Cu64"  for Ni64 target
//   "C11"   for B11_enriched and Si3N4_N14 targets
// ============================================================================
extern G4String radioisotopeToScore;

// ============================================================================
// TARGET PARAMETERS
// ============================================================================
// Fixed target diameter for point source beam with gaussian divergence
extern G4double targetDiameter;  // mm - diameter of the target
extern G4double targetThickness;  // mm - thickness of the target

// ============================================================================
// SIMULATION PARAMETERS  
// ============================================================================
extern G4int runNumber;      // Run number for this simulation
extern G4int numParticles;   // Total number of histories
extern G4bool saveSpectrum;  // Enable/disable proton spectrum saving

// ============================================================================
// OUTPUT FILE PATHS
// ============================================================================
extern G4String outputDir;   // Directory for output files

// ============================================================================
// Helper function to set radioisotope based on target material
// ============================================================================
void SetRadioisotopeFromTarget();

#endif