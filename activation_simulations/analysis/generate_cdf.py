#!/usr/bin/env python3
"""
Generate a C++ header file containing CDF tables for inverse transform sampling
of the proton energy spectrum from curry_2020_spectrum.csv
"""

import numpy as np
import os

def main():
    # Read the spectrum data manually (no pandas)
    script_dir = os.path.dirname(os.path.abspath(__file__))
    csv_path = os.path.join(script_dir, 'curry_2020_spectrum.csv')
    
    # Read CSV manually
    energy = []
    counts = []
    with open(csv_path, 'r') as f:
        header = f.readline()  # Skip header
        for line in f:
            parts = line.strip().split(',')
            if len(parts) >= 2:
                energy.append(float(parts[0]))
                counts.append(float(parts[1]))
    
    energy = np.array(energy)
    counts = np.array(counts)
    
    # Reverse to ascending order for proper integration (data is in descending order)
    energy = energy[::-1]
    counts = counts[::-1]
    
    # Compute the CDF using trapezoidal integration
    # First normalize the PDF
    integral = np.trapz(counts, energy)
    pdf = counts / integral
    
    # Compute CDF
    cdf = np.zeros_like(energy)
    for i in range(1, len(energy)):
        cdf[i] = cdf[i-1] + 0.5 * (pdf[i] + pdf[i-1]) * (energy[i] - energy[i-1])
    
    # Normalize CDF to ensure it ends at 1.0
    cdf = cdf / cdf[-1]
    
    # Write the header file
    header_path = os.path.join(script_dir, '..', 'include', 'EnergyCDF.hh')
    
    with open(header_path, 'w') as f:
        f.write("""#ifndef ENERGYCDF_HH
#define ENERGYCDF_HH

// Auto-generated CDF tables for inverse transform sampling of proton energy spectrum
// Generated from curry_2020_spectrum.csv

#include <vector>
#include <algorithm>
#include "G4SystemOfUnits.hh"

namespace EnergyCDF {

// Energy values in MeV (ascending order)
""")
        f.write(f"const int N_POINTS = {len(energy)};\n\n")
        
        f.write("const double ENERGY_TABLE[N_POINTS] = {\n    ")
        for i, e in enumerate(energy):
            f.write(f"{e:.6e}")
            if i < len(energy) - 1:
                f.write(", ")
                if (i + 1) % 6 == 0:
                    f.write("\n    ")
        f.write("\n};\n\n")
        
        f.write("const double CDF_TABLE[N_POINTS] = {\n    ")
        for i, c in enumerate(cdf):
            f.write(f"{c:.6e}")
            if i < len(cdf) - 1:
                f.write(", ")
                if (i + 1) % 6 == 0:
                    f.write("\n    ")
        f.write("\n};\n\n")
        
        # Write the inverse sampling function
        f.write("""
// Sample energy using inverse CDF transform
// Input: uniform random number u in [0, 1]
// Output: energy in MeV
inline G4double SampleEnergy(G4double u) {
    // Binary search to find the interval containing u
    int low = 0;
    int high = N_POINTS - 1;
    
    while (high - low > 1) {
        int mid = (low + high) / 2;
        if (CDF_TABLE[mid] <= u) {
            low = mid;
        } else {
            high = mid;
        }
    }
    
    // Linear interpolation between the two bracketing points
    G4double t = (u - CDF_TABLE[low]) / (CDF_TABLE[high] - CDF_TABLE[low]);
    G4double energy = ENERGY_TABLE[low] + t * (ENERGY_TABLE[high] - ENERGY_TABLE[low]);
    
    return energy * MeV;
}

// Get min and max energy values
inline G4double GetMinEnergy() { return ENERGY_TABLE[0] * MeV; }
inline G4double GetMaxEnergy() { return ENERGY_TABLE[N_POINTS-1] * MeV; }

} // namespace EnergyCDF

#endif
""")
    
    print(f"Generated CDF header file: {os.path.abspath(header_path)}")
    print(f"Energy range: {energy[0]:.4f} - {energy[-1]:.4f} MeV")
    print(f"Number of CDF points: {len(energy)}")

if __name__ == "__main__":
    main()
