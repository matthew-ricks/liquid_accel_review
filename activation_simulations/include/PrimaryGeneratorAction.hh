#ifndef PRIMARYGENERATORACTION_HH
#define PRIMARYGENERATORACTION_HH

#include "G4VUserPrimaryGeneratorAction.hh"
#include "globals.hh"
#include <fstream>
#include <vector>

class G4ParticleGun;
class G4Event;

class PrimaryGeneratorAction : public G4VUserPrimaryGeneratorAction {
public:
    PrimaryGeneratorAction();
    ~PrimaryGeneratorAction() override;

    void GeneratePrimaries(G4Event* event) override;

    // Accessor functions to get the stored energy and divergence angle for each event
    G4double GetEnergy() const { return fEnergy; }
    G4double GetThetaMax() const { return fThetaMax; }

    // Get the generated energy histogram data (for output)
    static const std::vector<G4double>& GetEnergyHistogram() { return fEnergyHistogram; }
    static const std::vector<G4double>& GetEnergyBinEdges() { return fEnergyBinEdges; }
    static void InitializeHistogram();

private:
    G4ParticleGun* fParticleGun;

    // Store the energy and divergence angle
    G4double fEnergy;
    G4double fThetaMax;

    // Generate energy using inverse CDF sampling
    G4double GenerateCustomEnergy();

    // Static histogram data for energy spectrum
    static std::vector<G4double> fEnergyHistogram;
    static std::vector<G4double> fEnergyBinEdges;
    static std::mutex fHistogramMutex;
    static const int fNumBins = 100;
};

#endif