#!/usr/bin/env python3
"""
Generate C++ header files containing CDF tables for inverse transform sampling
for both Curry and Treffert spectra
"""

import numpy as np
import os

def generate_cdf(csv_path, output_name, description):
    """Generate CDF header file for a given spectrum"""
    
    # Read CSV manually
    energy = []
    counts = []
    with open(csv_path, 'r') as f:
        # Try to skip header if it exists
        first_line = f.readline()
        try:
            parts = first_line.strip().split(',')
            energy.append(float(parts[0]))
            counts.append(float(parts[1]))
        except ValueError:
            pass  # Was a header, skip it
        
        for line in f:
            parts = line.strip().split(',')
            if len(parts) >= 2:
                energy.append(float(parts[0]))
                counts.append(float(parts[1]))
    
    energy = np.array(energy)
    counts = np.array(counts)
    
    # Check if data needs to be reversed (should be ascending)
    if energy[0] > energy[-1]:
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
    script_dir = os.path.dirname(os.path.abspath(__file__))
    header_path = os.path.join(script_dir, '..', 'include', f'EnergyCDF_{output_name}.hh')
    namespace = f"EnergyCDF_{output_name}"
    
    with open(header_path, 'w') as f:
        f.write(f"""#ifndef ENERGYCDF_{output_name.upper()}_HH
#define ENERGYCDF_{output_name.upper()}_HH

// Auto-generated CDF tables for inverse transform sampling
// {description}
// Generated from {os.path.basename(csv_path)}

#include <vector>
#include <algorithm>
#include "G4SystemOfUnits.hh"

namespace {namespace} {{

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

""")
        f.write(f"}} // namespace {namespace}\n\n")
        f.write("#endif\n")
    
    print(f"Generated CDF header file: {os.path.abspath(header_path)}")
    print(f"  Energy range: {energy[0]:.4f} - {energy[-1]:.4f} MeV")
    print(f"  Number of CDF points: {len(energy)}")
    print()
    
    return header_path

def main():
    script_dir = os.path.dirname(os.path.abspath(__file__))
    
    # Generate Curry spectrum CDF (protons)
    curry_csv = os.path.join(script_dir, '..', '..', 'curry_p_spectrum.csv')
    if os.path.exists(curry_csv):
        generate_cdf(curry_csv, 'Curry', 
                    'Proton spectrum from Curry et al. (E_L=74 MeV, 1.17e21 W/cm^2, Cryogenic H target)')
    else:
        print(f"Warning: {curry_csv} not found")
    
    # Generate Treffert spectrum CDF (deuterons)
    treffert_csv = os.path.join(script_dir, '..', '..', 'treffert_d_spectrum.csv')
    if os.path.exists(treffert_csv):
        generate_cdf(treffert_csv, 'Treffert',
                    'Deuteron spectrum from Treffert et al. (E_L=76 MeV, 1.2e21 W/cm^2, Cryogenic D2 target)')
    else:
        print(f"Warning: {treffert_csv} not found")

if __name__ == "__main__":
    main()
