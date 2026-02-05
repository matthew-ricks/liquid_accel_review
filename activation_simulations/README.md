# Radioisotope Production Simulation

Geant4 simulation for medical radioisotope production using laser-plasma accelerated protons and deuterons.

## Particle Spectra

### Proton Spectrum (Curry et al.)
- **Source**: Cryogenic hydrogen jet target at TPW laser
- **Laser energy**: 74 J
- **Intensity**: 1.17×10²¹ W/cm²
- **Energy range**: 4.4 - 52 MeV
- **Particle**: Protons

### Deuteron Spectrum (Treffert et al.)
- **Source**: Cryogenic deuterium jet target at TPW laser
- **Laser energy**: 76 J
- **Intensity**: 1.2×10²¹ W/cm²
- **Energy range**: 2.2 - 40 MeV
- **Particle**: Deuterons

## Target Materials and Nuclear Reactions

### Target Isotope Properties

| Target | Density (g/cm³) | Natural Abundance | Enrichment Required |
|--------|----------------|-------------------|---------------------|
| <sup>226</sup>Ra | 5.0 | ~0% (decay product) | Pure Ra-226 |
| <sup>48</sup>Ca | 1.55 | 0.187% | 100% enriched |
| <sup>160</sup>Gd | 7.90 | 21.86% | 100% enriched |
| <sup>176</sup>Yb | 6.90 | 12.76% | 100% enriched |

### Proton-Induced Reactions

1. **<sup>226</sup>Ra(p,2n)<sup>225</sup>Ac**
   - Target: Pure <sup>226</sup>Ra metal (ρ = 5.0 g/cm³)
   - Product: <sup>225</sup>Ac (t₁/₂ = 10.0 days)
   - Application: Targeted alpha therapy (cancer treatment)
   - Threshold: ~16 MeV

2. **<sup>48</sup>Ca(p,2n)<sup>47</sup>Sc**
   - Target: Enriched <sup>48</sup>Ca metal (ρ = 1.55 g/cm³)
   - Product: <sup>47</sup>Sc (t₁/₂ = 3.35 days)
   - Application: Theranostics (pairs with <sup>44</sup>Sc)
   - Threshold: ~15 MeV

### Deuteron-Induced Reactions

3. **<sup>160</sup>Gd(d,n)<sup>161</sup>Tb**
   - Target: Enriched <sup>160</sup>Gd metal (ρ = 7.90 g/cm³)
   - Product: <sup>161</sup>Tb (t₁/₂ = 6.89 days)
   - Application: Theranostics, SPECT imaging
   - Threshold: ~3 MeV

4. **<sup>176</sup>Yb(d,x)<sup>177g</sup>Lu**
   - Target: Enriched <sup>176</sup>Yb metal (ρ = 6.90 g/cm³)
   - Product: <sup>177g</sup>Lu (t₁/₂ = 6.65 days)
   - Application: Cancer therapy (177Lu-DOTATATE)
   - Threshold: varies (complex reaction channels)

## Building the Simulation

### Prerequisites
- Geant4 (with multithreading support)
- CMake
- C++ compiler

### Generate CDF Files (One Time Setup)
```bash
cd analysis
python3 generate_cdf_both.py
cd ..
```

This creates the cumulative distribution function files needed for sampling particle energies from the experimental spectra.

### Build
```bash
mkdir -p build
cd build
cmake ..
make -j$(nproc)
```

## Running Simulations

### Command-Line Usage

```bash
./read_iso <run_number> [spectrum] [target]
```

**Parameters:**
- `run_number`: Integer run identifier (required)
- `spectrum`: Particle type - "proton" or "deuteron" (optional)
- `target`: Target material (optional)
  - Proton targets: `Ra226`, `Ca48`
  - Deuteron targets: `Gd160`, `Yb176`
  - Other: `Ni64`, `B11_enriched`, `Si3N4_N14`

### Examples

```bash
# Proton reactions
./rad_iso 1 proton Ra226    # Ra226(p,2n)Ac225
./rad_ios 1 proton Ca48     # Ca48(p,2n)Sc47

# Deuteron reactions
./rad_iso 1 deuteron Gd160  # Gd160(d,n)Tb161
./rad_iso 1 deuteron Yb176  # Yb176(d,x)Lu177g

# Use defaults from MyGlobals.cc
./rad_iso 1
```

### Setting Defaults

Edit `src/MyGlobals.cc` to change default parameters:

```cpp
// Spectrum selection
G4String spectrumType = "proton";      // or "deuteron"

// Target material
G4String targetMaterial = "Ra226";     // or Ca48, Gd160, Yb176, etc.

// Simulation parameters
G4int numParticles = 1e5;              // Number of histories
G4double targetThickness = 2.0;        // mm
G4double targetDiameter = 50.0;        // mm
```

Rebuild after editing source files: `cd build && make -j$(nproc)`

## Output Files

Output files are saved to `../data/` with the format:
```
<spectrum>_<Target>_<Isotope>_run<N>_<particles>p_<thickness>mm_production.csv
```

Example: `proton_Ra226_Ac225_run1_10000000p_1.1000mm_production.csv`

### Output Format (CSV)

Each line contains information about a produced radioisotope:
```
x, y, z, energy, time, eventID, particleName, processName
```

- `x, y, z`: Production position in mm
- `energy`: Kinetic energy at creation in MeV
- `time`: Global time in ns
- `eventID`: Event number
- `particleName`: Isotope name (e.g., "Ac225", "Sc47", "Tb161")
- `processName`: Nuclear process that created it

## Simulation Details

### Geometry
- Cylindrical target with user-defined thickness and diameter
- Point source positioned 5 cm upstream of target
- Gaussian angular divergence (FWHM = 11.7°)

### Physics
- Uses Geant4 QGSP_BIC_HP physics list
- Includes all hadronic interactions
- Tracks all nuclear reaction products

### Scoring
- Records all isotopes with Z > 1
- Excludes target material isotopes from output
- One entry per unique isotope created per event

## Cross Section Data

Experimental cross section data used for analysis (not directly in simulation):
- `cross_sections/rap25act.txt` - <sup>226</sup>Ra(p,2n)<sup>225</sup>Ac
- `cross_sections/cap47sct.txt` - <sup>48</sup>Ca(p,2n)<sup>47</sup>Sc
- `cross_sections/gdd61tbt.txt` - <sup>160</sup>Gd(d,n)<sup>161</sup>Tb
- `cross_sections/yb6x7lut.txt` - <sup>176</sup>Yb(d,x)<sup>177g</sup>Lu

These are used for post-processing and yield calculations in the analysis scripts.

## References

- Curry et al. - Proton spectrum from cryogenic hydrogen jet
- Treffert et al. - Deuteron spectrum from cryogenic deuterium jet
