#!/usr/bin/env python3
"""
Helper script to run simulations with both Curry and Treffert spectra
"""

import subprocess
import os
import sys

def modify_spectrum_type(spectrum_type):
    """Modify MyGlobals.cc to set the spectrum type"""
    globals_file = '../src/MyGlobals.cc'
    
    with open(globals_file, 'r') as f:
        content = f.read()
    
    # Replace the spectrum type line
    if 'G4String spectrumType = "Curry";' in content:
        content = content.replace('G4String spectrumType = "Curry";', 
                                 f'G4String spectrumType = "{spectrum_type}";')
    elif 'G4String spectrumType = "Treffert";' in content:
        content = content.replace('G4String spectrumType = "Treffert";', 
                                 f'G4String spectrumType = "{spectrum_type}";')
    else:
        print("Error: Could not find spectrum type in MyGlobals.cc")
        return False
    
    with open(globals_file, 'w') as f:
        f.write(content)
    
    print(f"✓ Set spectrum type to: {spectrum_type}")
    return True

def build_simulation():
    """Build the simulation"""
    print("\nBuilding simulation...")
    result = subprocess.run(['make', '-j'], capture_output=True, text=True)
    if result.returncode != 0:
        print("Error building simulation:")
        print(result.stderr)
        return False
    print("✓ Build complete")
    return True

def run_simulation(run_number):
    """Run the simulation"""
    print(f"\nRunning simulation (run {run_number})...")
    result = subprocess.run(['./material_damage', str(run_number)], 
                          capture_output=True, text=True)
    if result.returncode != 0:
        print("Error running simulation:")
        print(result.stderr)
        return False
    
    # Print key output lines
    for line in result.stdout.split('\n'):
        if 'Spectrum type:' in line or 'Target material:' in line or \
           'Scoring isotope:' in line or 'Number of particles:' in line or \
           'Total' in line:
            print(line)
    
    return True

def main():
    # Check if we're in the build directory
    if not os.path.exists('material_damage'):
        print("Error: Please run this script from the build directory")
        print("Usage: cd build && python3 ../analysis/run_both_spectra.py [start_run_number]")
        sys.exit(1)
    
    # Get starting run number
    start_run = 1
    if len(sys.argv) > 1:
        start_run = int(sys.argv[1])
    
    spectra = ['Curry', 'Treffert']
    
    print("=" * 60)
    print("Running simulations with both Curry and Treffert spectra")
    print("=" * 60)
    
    for i, spectrum in enumerate(spectra):
        run_num = start_run + i
        
        print(f"\n{'='*60}")
        print(f"SPECTRUM: {spectrum} (run {run_num})")
        print(f"{'='*60}")
        
        # Modify spectrum type
        if not modify_spectrum_type(spectrum):
            sys.exit(1)
        
        # Rebuild
        if not build_simulation():
            sys.exit(1)
        
        # Run
        if not run_simulation(run_num):
            sys.exit(1)
    
    print(f"\n{'='*60}")
    print("✓ All simulations complete!")
    print(f"{'='*60}")
    print(f"\nOutput files:")
    for i, spectrum in enumerate(spectra):
        run_num = start_run + i
        print(f"  - ../data/run_{run_num}_*_production.csv ({spectrum} spectrum)")

if __name__ == "__main__":
    main()
