#include "DetectorConstruction.hh"
#include "G4Tubs.hh"
#include "G4Box.hh"
#include "G4LogicalVolume.hh"
#include "G4PVPlacement.hh"
#include "G4NistManager.hh"
#include "G4SystemOfUnits.hh"
#include "G4Element.hh"
#include "G4Material.hh"
#include "G4Isotope.hh"
#include "G4VisAttributes.hh"
#include "G4Colour.hh"
#include "MyGlobals.hh"

DetectorConstruction::DetectorConstruction() : G4VUserDetectorConstruction() {}

DetectorConstruction::~DetectorConstruction() {}

G4VPhysicalVolume* DetectorConstruction::Construct() {
    G4NistManager* nist = G4NistManager::Instance();

    // --- Define vacuum (Galactic) ------------------------------------------
    G4Material* vacuum = nist->FindOrBuildMaterial("G4_Galactic");

    // --- Define world volume -----------------------------------------------
    G4double world_size = 100.0 * mm;  // 100mm half-size (200mm total)
    G4Box* worldBox = new G4Box("World", world_size, world_size, world_size);
    G4LogicalVolume* worldLog = new G4LogicalVolume(worldBox, vacuum, "World");
    
    // Make world volume invisible
    G4VisAttributes* worldVisAtt = new G4VisAttributes(false);  // invisible
    worldLog->SetVisAttributes(worldVisAtt);
    
    G4VPhysicalVolume* worldPhys = new G4PVPlacement(0, G4ThreeVector(), worldLog, "World", 0, false, 0, true);

    // --- Target parameters (fixed) ------------------------------------------
    // Target thickness from global variable
    G4double target_thickness = targetThickness * mm;
    // Target radius (fixed at 20mm diameter = 10mm radius)
    G4double target_radius = targetDiameter / 2.0 * mm;
    // Position target front surface at z=0, so center is at z=thickness/2
    G4double target_z_position = target_thickness / 2;

    // --- Target material selection ------------------------------------------
    G4String target_identifier = "Target";
    G4Material* target_composition = nullptr;
    G4Colour target_color(0.5, 0.5, 0.5);  // Default grey

    if (targetMaterial == "Ra226") {
        target_identifier = "Ra226_Target";
        
        // Create Ra226 isotope (pure radium-226)
        G4Isotope* isotopeRa226 = new G4Isotope("Ra226", 88, 226, 226.025410 * g / mole);
        G4Element* Ra226 = new G4Element("Radium-226", "Ra226", 1);
        Ra226->AddIsotope(isotopeRa226, 100.0 * perCent);
        
        // Metallic radium density: 5.0 g/cm3
        target_composition = new G4Material("Ra226_Metal", 5.0 * g / cm3, 1);
        target_composition->AddElement(Ra226, 1);
        
        target_color = G4Colour(0.9, 0.9, 0.9);  // Silver-white for Ra
        G4cout << "Target: Ra226 (pure) for Ac225 production via Ra226(p,2n)Ac225" << G4endl;
    }
    else if (targetMaterial == "Ca48") {
        target_identifier = "Ca48_Target";
        
        // Create Ca48 isotope (enriched calcium-48)
        G4Isotope* isotopeCa48 = new G4Isotope("Ca48", 20, 48, 47.952534 * g / mole);
        G4Element* Ca48 = new G4Element("Calcium-48", "Ca48", 1);
        Ca48->AddIsotope(isotopeCa48, 100.0 * perCent);
        
        // Metallic calcium density: 1.55 g/cm3
        target_composition = new G4Material("Ca48_Metal", 1.55 * g / cm3, 1);
        target_composition->AddElement(Ca48, 1);
        
        target_color = G4Colour(0.9, 0.7, 0.2);  // Orange-ish for Ca48
        G4cout << "Target: Ca48 (enriched) for Sc47 production via Ca48(p,2n)Sc47" << G4endl;
    }
    else if (targetMaterial == "Gd160") {
        target_identifier = "Gd160_Target";
        
        // Create Gd160 isotope (enriched gadolinium-160)
        G4Isotope* isotopeGd160 = new G4Isotope("Gd160", 64, 160, 159.927054 * g / mole);
        G4Element* Gd160 = new G4Element("Gadolinium-160", "Gd160", 1);
        Gd160->AddIsotope(isotopeGd160, 100.0 * perCent);
        
        // Metallic gadolinium density: 7.90 g/cm3
        target_composition = new G4Material("Gd160_Metal", 7.90 * g / cm3, 1);
        target_composition->AddElement(Gd160, 1);
        
        target_color = G4Colour(0.7, 0.5, 0.9);  // Purple-ish for Gd
        G4cout << "Target: Gd160 (enriched) for Tb161 production via Gd160(d,n)Tb161" << G4endl;
    }
    else if (targetMaterial == "Yb176") {
        target_identifier = "Yb176_Target";
        
        // Create Yb176 isotope (enriched ytterbium-176)
        G4Isotope* isotopeYb176 = new G4Isotope("Yb176", 70, 176, 175.942572 * g / mole);
        G4Element* Yb176 = new G4Element("Ytterbium-176", "Yb176", 1);
        Yb176->AddIsotope(isotopeYb176, 100.0 * perCent);
        
        // Metallic ytterbium density: 6.90 g/cm3
        target_composition = new G4Material("Yb176_Metal", 6.90 * g / cm3, 1);
        target_composition->AddElement(Yb176, 1);
        
        target_color = G4Colour(0.9, 0.3, 0.6);  // Pink-ish for Yb
        G4cout << "Target: Yb176 (enriched) for Lu177g production via Yb176(d,x)Lu177g" << G4endl;
    }
    else if (targetMaterial == "Ni64") {
        target_identifier = "Ni64_Target";
        
        // Create Ni64 isotope (enriched nickel-64)
        G4Isotope* isotopeNi64 = new G4Isotope("Ni64", 28, 64, 63.92797 * g / mole);
        G4Element* Ni64 = new G4Element("Nickel-64", "Ni64", 1);
        Ni64->AddIsotope(isotopeNi64, 100.0 * perCent);
        
        // Metallic nickel density: 8.908 g/cm3
        target_composition = new G4Material("Ni64_Metal", 8.908 * g / cm3, 1);
        target_composition->AddElement(Ni64, 1);
        
        target_color = G4Colour(0.6, 0.6, 0.7);  // Silver-ish for Ni
        G4cout << "Target: Ni64 (enriched) for Cu64 production" << G4endl;
    }
    else if (targetMaterial == "B11_enriched") {
        target_identifier = "B11_enriched_Target";
        
        // Create enriched B11 isotope (100% enriched)
        G4Isotope* isotopeB11 = new G4Isotope("B11", 5, 11, 11.00931 * g / mole);
        G4Element* B11 = new G4Element("Boron-11", "B11", 1);
        B11->AddIsotope(isotopeB11, 100.0 * perCent);
        
        // Metallic boron density: 2.34 g/cm3
        target_composition = new G4Material("B11_Metal", 2.34 * g / cm3, 1);
        target_composition->AddElement(B11, 1);
        
        target_color = G4Colour(0.3, 0.8, 0.3);  // Green-ish for Boron
        G4cout << "Target: Enriched B11 (100%) for C11 production" << G4endl;
        G4cout << "  C11 produced via: B11(p,n)C11" << G4endl;
    }
    else if (targetMaterial == "Si3N4_N14") {
        target_identifier = "Si3N4_N14_Target";
        
        // Create enriched N14 isotope (natural nitrogen is already 99.6% N14)
        G4Isotope* isotopeN14 = new G4Isotope("N14", 7, 14, 14.003074 * g / mole);
        G4Element* N14 = new G4Element("Nitrogen-14", "N14", 1);
        N14->AddIsotope(isotopeN14, 100.0 * perCent);
        
        // Silicon from NIST (natural)
        G4Element* Si = nist->FindOrBuildElement("Si");
        
        // Silicon nitride Si3N4 with enriched N14
        // Base Si3N4 density: 3.17 g/cm3
        target_composition = new G4Material("Si3N4_N14", 3.17 * g / cm3, 2);
        target_composition->AddElement(Si, 3);      // Si3
        target_composition->AddElement(N14, 4);     // N4 (enriched N14)
        
        target_color = G4Colour(0.3, 0.3, 0.8);  // Blue-ish for Si3N4
        G4cout << "Target: Si3N4 with enriched N14 for C11 production" << G4endl;
        G4cout << "  C11 produced via: N14(p,alpha)C11" << G4endl;
    }
    else {
        G4cout << "ERROR: Unknown target material '" << targetMaterial << "'" << G4endl;
        G4cout << "Valid options: Ra226, Ca48, Gd160, Yb176, Ni64, B11_enriched, Si3N4_N14" << G4endl;
        G4cout << "Defaulting to Ra226" << G4endl;
        
        target_identifier = "Ra226_Target";
        G4Isotope* isotopeRa226 = new G4Isotope("Ra226", 88, 226, 226.025410 * g / mole);
        G4Element* Ra226 = new G4Element("Radium-226", "Ra226", 1);
        Ra226->AddIsotope(isotopeRa226, 100.0 * perCent);
        target_composition = new G4Material("Ra226_Metal", 5.0 * g / cm3, 1);
        target_composition->AddElement(Ra226, 1);
        target_color = G4Colour(0.9, 0.9, 0.9);
    }

    G4cout << "Target geometry: " << target_thickness/mm << " mm thick, " 
           << target_radius/mm << " mm radius" << G4endl;
    G4cout << "Target material density: " << target_composition->GetDensity()/(g/cm3) 
           << " g/cm3" << G4endl;

    // --- Target geometry ---------------------------------------------------
    G4Tubs* targetTube = new G4Tubs(target_identifier, 0, target_radius, 
                                    target_thickness / 2, 0 * deg, 360 * deg);
    G4LogicalVolume* targetLog = new G4LogicalVolume(targetTube, target_composition, 
                                                      target_identifier);
    
    // Set visualization attributes
    G4VisAttributes* targetVisAtt = new G4VisAttributes(target_color);
    targetVisAtt->SetForceSolid(true);
    targetLog->SetVisAttributes(targetVisAtt);
    
    new G4PVPlacement(0, G4ThreeVector(0, 0, target_z_position), targetLog, 
                      target_identifier, worldLog, false, 0, true);

    return worldPhys;
}

void DetectorConstruction::SetTargetZPosition(G4double zPos) {
    fTargetZPosition = zPos;
}