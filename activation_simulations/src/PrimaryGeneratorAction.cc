#include "PrimaryGeneratorAction.hh"
#include "MyGlobals.hh"
#include "EnergyCDF_Curry.hh"
#include "EnergyCDF_Treffert.hh"
#include "G4ParticleGun.hh"
#include "G4ParticleTable.hh"
#include "G4SystemOfUnits.hh"
#include "Randomize.hh"
#include <cmath>
#include <fstream>
#include <mutex>

// Initialize static members
std::vector<G4double> PrimaryGeneratorAction::fEnergyHistogram;
std::vector<G4double> PrimaryGeneratorAction::fEnergyBinEdges;
std::mutex PrimaryGeneratorAction::fHistogramMutex;

void PrimaryGeneratorAction::InitializeHistogram() {
    // Initialize histogram with bin edges from CDF energy range
    G4double minE, maxE;
    
    if (spectrumType == "proton") {
        minE = EnergyCDF_Curry::GetMinEnergy() / MeV;
        maxE = EnergyCDF_Curry::GetMaxEnergy() / MeV;
    } else if (spectrumType == "deuteron") {
        minE = EnergyCDF_Treffert::GetMinEnergy() / MeV;
        maxE = EnergyCDF_Treffert::GetMaxEnergy() / MeV;
    } else {
        G4cerr << "ERROR: Unknown spectrum type '" << spectrumType << "'" << G4endl;
        G4cerr << "Valid options are: 'proton' or 'deuteron'" << G4endl;
        exit(1);
    }
    
    fEnergyBinEdges.resize(fNumBins + 1);
    fEnergyHistogram.resize(fNumBins, 0.0);
    
    G4double binWidth = (maxE - minE) / fNumBins;
    for (int i = 0; i <= fNumBins; ++i) {
        fEnergyBinEdges[i] = minE + i * binWidth;
    }
    
    G4cout << "Using " << spectrumType << " spectrum" << G4endl;
    G4cout << "Energy histogram initialized: " << fNumBins << " bins from " 
           << minE << " to " << maxE << " MeV" << G4endl;
}

PrimaryGeneratorAction::PrimaryGeneratorAction()
    : G4VUserPrimaryGeneratorAction(), fParticleGun(nullptr), fEnergy(0), fThetaMax(0) {
    G4int n_particle = 1;
    fParticleGun = new G4ParticleGun(n_particle);

    // Set particle type based on spectrum
    G4ParticleDefinition* particle;
    if (spectrumType == "proton") {
        particle = G4ParticleTable::GetParticleTable()->FindParticle("proton");
    } else if (spectrumType == "deuteron") {
        particle = G4ParticleTable::GetParticleTable()->FindParticle("deuteron");
    } else {
        G4cerr << "ERROR: Unknown spectrum type '" << spectrumType << "'" << G4endl;
        particle = G4ParticleTable::GetParticleTable()->FindParticle("proton");
    }
    fParticleGun->SetParticleDefinition(particle);

    // Default parameters
    fParticleGun->SetParticleEnergy(10 * MeV);  // Will be set dynamically
    fParticleGun->SetParticlePosition(G4ThreeVector(0., 0., -50.*mm));  // Start 50mm before target
}

PrimaryGeneratorAction::~PrimaryGeneratorAction() {
    delete fParticleGun;
}

void PrimaryGeneratorAction::GeneratePrimaries(G4Event* event) {
    // Generate energy using inverse CDF sampling from the spectrum
    fEnergy = GenerateCustomEnergy();
    fParticleGun->SetParticleEnergy(fEnergy);

    // Fill histogram (thread-safe) only if spectrum saving is enabled
    if (saveSpectrum) {
        std::lock_guard<std::mutex> lock(fHistogramMutex);
        if (!fEnergyHistogram.empty()) {
            G4double energyMeV = fEnergy / MeV;
            int bin = (int)((energyMeV - fEnergyBinEdges[0]) / 
                           (fEnergyBinEdges[1] - fEnergyBinEdges[0]));
            if (bin >= 0 && bin < fNumBins) {
                fEnergyHistogram[bin] += 1.0;
            }
        }
    }

    // Gaussian angular divergence with FWHM = 11.7 degrees
    // FWHM = 2.355 * sigma, so sigma = FWHM / 2.355
    const G4double fwhm = 11.7;  // degrees
    const G4double sigma = fwhm / 2.355;  // degrees
    fThetaMax = fwhm / 2.0;  // Store half-angle for reference

    // Sample polar angle from gaussian distribution (in degrees)
    G4double theta = CLHEP::RandGauss::shoot(0., sigma);
    theta *= CLHEP::pi / 180.0;  // Convert to radians
    
    // Sample azimuthal angle uniformly
    G4double phi = CLHEP::RandFlat::shoot(0., 2. * CLHEP::pi);

    // Set momentum direction (beam along +z axis)
    G4ThreeVector direction(std::sin(theta) * std::cos(phi), 
                           std::sin(theta) * std::sin(phi), 
                           std::cos(theta));
    fParticleGun->SetParticleMomentumDirection(direction);

    // Point source at fixed position (no beam radius), 5 cm before target
    fParticleGun->SetParticlePosition(G4ThreeVector(0., 0., -50.*mm));

    fParticleGun->GeneratePrimaryVertex(event);
}

G4double PrimaryGeneratorAction::GenerateCustomEnergy() {
    // Use inverse CDF sampling from the selected spectrum
    G4double u = CLHEP::RandFlat::shoot(0., 1.);
    
    if (spectrumType == "proton") {
        return EnergyCDF_Curry::SampleEnergy(u);
    } else if (spectrumType == "deuteron") {
        return EnergyCDF_Treffert::SampleEnergy(u);
    } else {
        G4cerr << "ERROR: Unknown spectrum type '" << spectrumType << "'" << G4endl;
        return 10.0 * MeV;  // Fallback
    }
}