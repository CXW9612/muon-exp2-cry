#include "DetectorConstruction.hh"
#include "ConfigManager.hh"
#include "ScintillatorSD.hh"

#include <G4NistManager.hh>
#include <G4Box.hh>
#include <G4Trd.hh>
#include <G4LogicalVolume.hh>
#include <G4PVPlacement.hh>
#include <G4RotationMatrix.hh>
#include <G4ThreeVector.hh>
#include <G4SystemOfUnits.hh>
#include <G4VisAttributes.hh>
#include <G4SDManager.hh>
#include <G4Colour.hh>
#include <G4LogicalVolumeStore.hh>
#include "BOptrMultiParticleChangeCrossSection.hh"

DetectorConstruction::DetectorConstruction() {}
DetectorConstruction::~DetectorConstruction() {}

G4VPhysicalVolume* DetectorConstruction::Construct() {
    auto nist = G4NistManager::Instance();
    const auto& cfg = fConfig.GetConfig();

    // ── World ──
    auto worldMat = nist->FindOrBuildMaterial("G4_AIR");
    auto worldSize = cfg.world.size;
    auto worldSolid = new G4Box("World", worldSize[0]*m/2, worldSize[1]*m/2, worldSize[2]*m/2);
    auto worldLV = new G4LogicalVolume(worldSolid, worldMat, "World");
    worldLV->SetVisAttributes(new G4VisAttributes(false));
    worldPhys_ = new G4PVPlacement(nullptr, G4ThreeVector(), worldLV, "World", nullptr, false, 0);

    auto scintMat = nist->FindOrBuildMaterial("G4_PLASTIC_SC_VINYLTOLUENE");
    if (!scintMat) scintMat = nist->FindOrBuildMaterial("G4_POLYSTYRENE");
    auto ironMat  = nist->FindOrBuildMaterial("G4_Fe");
    auto leadMat  = nist->FindOrBuildMaterial("G4_Pb");

    const auto& lyr = cfg.layer;
    layerLVs_.clear();

    // ── Z stacking (Z=0 = top of iron plate 0 = bottom of scintillator-0) ──
    double zPlate = 0.0;

    for (int iP = 0; iP < lyr.n_plates; iP++) {
        double leg    = getCfg(lyr.leg,    iP, 2.0)   * cm;
        double length = getCfg(lyr.length, iP, 130.0) * cm;
        double thick  = lyr.plate_thickness * cm;
        bool isScint  = getCfg(lyr.is_scintillator, iP, true);

        // ── Iron plate ──
        auto* plateSolid = new G4Box("FePlate_" + std::to_string(iP),
            length/2 + 2*cm, length/2 + 2*cm, thick/2);
        auto* plateLV = new G4LogicalVolume(plateSolid, ironMat,
            "FePlate_" + std::to_string(iP) + "_LV");
        plateLV->SetVisAttributes(new G4VisAttributes(G4Colour(0.5, 0.5, 0.5, 0.8)));
        new G4PVPlacement(nullptr,
            G4ThreeVector(0, 0, zPlate - thick/2), plateLV,
            "FePlate_" + std::to_string(iP), worldLV, false, iP*20000);

        // ── zTop for scintillator: iP=3 raised by shield thickness ──
        double zScint = (iP == 3 && cfg.shield.enabled)
            ? zPlate + cfg.shield.thickness * cm : zPlate;

        if (isScint) {
            // ── Shield plate between Fe3 and Scint3 (config) ──
            if (iP == 3 && cfg.shield.enabled) {
                double shieldThick = cfg.shield.thickness * cm;
                auto* shieldMat = nist->FindOrBuildMaterial(cfg.shield.material);
                if (!shieldMat) {
                    G4cerr << "[DetectorConstruction] Shield material not found: "
                           << cfg.shield.material
                           << ", falling back to G4_STAINLESS-STEEL" << G4endl;
                    shieldMat = nist->FindOrBuildMaterial("G4_STAINLESS-STEEL");
                }
                auto* shieldSolid = new G4Box("Shield_L3",
                    length/2 + 2*cm, length/2 + 2*cm, shieldThick/2);
                auto* shieldLV = new G4LogicalVolume(shieldSolid, shieldMat,
                    "Shield_L3_LV");
                shieldLV->SetVisAttributes(
                    new G4VisAttributes(G4Colour(0.4, 0.5, 0.6, 0.9)));
                new G4PVPlacement(nullptr,
                    G4ThreeVector(0, 0, zPlate + shieldThick/2), shieldLV,
                    "Shield_L3", worldLV, false, 35000);
                G4cout << "[DetectorConstruction]   Shield "
                       << cfg.shield.thickness << " cm  "
                       << cfg.shield.material << "  z=["
                       << zPlate/cm << ", "
                       << (zPlate + shieldThick)/cm << "] cm" << G4endl;
            }

            int scintIdx = iP;
            if (iP <= 1) scintIdx = iP + 1;
            BuildScintillatorDoubleLayer(worldLV, scintMat,
                "Layer" + std::to_string(iP), zScint,
                scintIdx, length, leg,
                lyr.strip_gap * cm,
                lyr.strip_height * cm,
                lyr.strip_shape);
        } else {
            // ── Lead block (target material, size from config) ──
            const auto& tgt = cfg.target;
            auto* tgtMat = nist->FindOrBuildMaterial(tgt.material);
            if (!tgtMat) {
                G4cerr << "[DetectorConstruction] Target material not found: "
                       << tgt.material << ", falling back to G4_Pb" << G4endl;
                tgtMat = leadMat;
            }
            double tgtHalfX = tgt.size[0] * cm / 2;
            double tgtHalfY = (tgt.size.size() > 1 ? tgt.size[1] : tgt.size[0]) * cm / 2;
            double tgtHalfZ = (tgt.size.size() > 2 ? tgt.size[2] : tgt.size[0]) * cm / 2;
            auto* tgtSolid = new G4Box("Target_" + std::to_string(iP),
                tgtHalfX, tgtHalfY, tgtHalfZ);
            auto* tgtLV = new G4LogicalVolume(tgtSolid, tgtMat,
                "Target_" + std::to_string(iP) + "_LV");
            tgtLV->SetVisAttributes(new G4VisAttributes(G4Colour(0.6, 0.6, 0.7, 0.9)));
            new G4PVPlacement(nullptr,
                G4ThreeVector(0, 0, zPlate + tgtHalfZ), tgtLV,
                "Target_" + std::to_string(iP), worldLV, false, iP*30000);

            G4cout << "[DetectorConstruction] Plate " << iP
                   << "  Target " << tgt.material
                   << "  " << tgt.size[0] << "×" << tgtHalfY*2
                   << "×" << tgtHalfZ*2 << " cm³  z=["
                   << zPlate/cm << ", " << (zPlate/cm + tgtHalfZ*2/cm)
                   << "] cm" << G4endl;
        }

        double gap = getCfg(lyr.gap, iP, 22.5) * cm;
        double prevZ = zPlate;
        zPlate -= gap;

        G4cout << "[DetectorConstruction] Plate " << iP
               << " top=" << prevZ/cm
               << " cm  gap=" << gap/cm << " cm" << G4endl;
    }

    G4cout << "[DetectorConstruction] Total plates: " << lyr.n_plates << G4endl;
    // Biasing: attach muon trident bias operator to target volume
    if (fConfig.Physics().bias_enabled) {
        G4LogicalVolume* targetLV = G4LogicalVolumeStore::GetInstance()->GetVolume("Target_2_LV");
        if (targetLV) {
            auto* bias = new BOptrMultiParticleChangeCrossSection("muToMuonPairProd");
            bias->AddParticle("mu-", 1e100, 0.0, "muToMuonPairProd");
            bias->AddParticle("mu+", 1e100, 0.0, "muToMuonPairProd");
            bias->AttachTo(targetLV);
            G4cout << "[DetectorConstruction] Bias attached to Target_2, factor=1e100" << G4endl;
        } else {
            G4cout << "[DetectorConstruction] WARNING: Target_2 not found, bias not attached" << G4endl;
        }
    }

    return worldPhys_;
}

void DetectorConstruction::BuildScintillatorDoubleLayer(
    G4LogicalVolume* motherLV, G4Material* scintMat,
    const G4String& name, double zTop,
    int layerId, double stripLength, double leg, double stripGap, double stripHeight,
    const std::string& stripShape)
{
    const G4bool checkOverlaps = false;

    double height = stripHeight;

    bool isRect = (stripShape == "rectangle");

    double base  = isRect ? 10.0 * mm : leg;
    double pitch = isRect ? base : (base + 2.0 * stripGap);

    int nPerRow = std::max(2, (int)(stripLength / pitch));
    if (nPerRow % 2 != 0) nPerRow++;
    double cIdx = 0.5 * (nPerRow - 1);

    // ── Solids ──
    G4VSolid *solidX = nullptr, *solidY = nullptr;
    G4RotationMatrix* rotY = nullptr;

    if (isRect) {
        // Rectangular bars: X strip = G4Box(10mm, stripLength/2, 5mm)
        solidX = new G4Box(name + "_bar",
            base/2, stripLength/2, height/2);  // dx,dy,dz half-lengths
        // Y strips: same bar, rotated 90° around Z so cross-section is in YZ
        solidY = new G4Box(name + "_bar_Y",
            stripLength/2, base/2, height/2);  // dx,dy,dz (long in X, cross in YZ)
    } else {
        // Triangular strips
        solidX = new G4Trd(name + "_up",
            base/2, 0*mm, stripLength/2, stripLength/2, height/2);
        solidY = new G4Trd(name + "_up_Y",
            base/2, 0*mm, stripLength/2, stripLength/2, height/2);
        rotY = new G4RotationMatrix();
        rotY->rotateZ(90.*deg);
    }

    double zY = zTop + height/2;
    int yBase = layerId * 10000 + 1;
    int yIdx = 0;

    // ── Y sub-layer ──
    for (int i = 0; i < nPerRow; i++) {
        double off = (i - cIdx) * pitch;

        if (isRect) {
            auto* lv = new G4LogicalVolume(solidY, scintMat,
                name + "_Y_" + std::to_string(i) + "_LV");
            lv->SetVisAttributes(new G4VisAttributes(G4Colour(0.2, 0.8, 0.3, 0.9)));
            new G4PVPlacement(nullptr, G4ThreeVector(0, off, zY), lv,
                name + "_Y_" + std::to_string(i), motherLV,
                false, yBase + yIdx, checkOverlaps);
            layerLVs_.push_back(lv);
            yIdx++;
        } else {
            // Triangle: row 1 apex up, row 2 apex down
            double rowOff = 0.5 * pitch;
            auto* lv1 = new G4LogicalVolume(solidY, scintMat,
                name + "_Y1_" + std::to_string(i) + "_LV");
            lv1->SetVisAttributes(new G4VisAttributes(G4Colour(1.0, 0.6, 0.2, 0.9)));
            new G4PVPlacement(rotY, G4ThreeVector(0, off, zY), lv1,
                name + "_Y1_" + std::to_string(i), motherLV,
                false, yBase + yIdx, checkOverlaps);
            layerLVs_.push_back(lv1); yIdx++;

            auto* lv2 = new G4LogicalVolume(
                new G4Trd(name + "_down", 0*mm, base/2, stripLength/2, stripLength/2, height/2),
                scintMat, name + "_Y2_" + std::to_string(i) + "_LV");
            lv2->SetVisAttributes(new G4VisAttributes(G4Colour(0.9, 0.3, 0.3, 0.9)));
            new G4PVPlacement(rotY, G4ThreeVector(0, off + rowOff, zY), lv2,
                name + "_Y2_" + std::to_string(i), motherLV,
                false, yBase + yIdx, checkOverlaps);
            layerLVs_.push_back(lv2); yIdx++;
        }
    }

    // Extra strip at positive edge (triangle only)
    if (!isRect) {
        double rowOff = 0.5 * pitch;
        double offExtra = (cIdx + 1.0) * pitch;
        auto* lvExtra = new G4LogicalVolume(solidY, scintMat, name + "_Y_extra_LV");
        lvExtra->SetVisAttributes(new G4VisAttributes(G4Colour(1.0, 0.6, 0.2, 0.9)));
        new G4PVPlacement(rotY, G4ThreeVector(0, offExtra, zY), lvExtra,
            name + "_Y_extra", motherLV, false, yBase + yIdx, checkOverlaps);
        layerLVs_.push_back(lvExtra); yIdx++;
    }

    // ── X sub-layer ──
    double zX = zTop + height + height/2;
    int xBase = layerId * 1000 + 1;
    int xIdx = 0;

    for (int i = 0; i < nPerRow; i++) {
        double off = (i - cIdx) * pitch;

        if (isRect) {
            auto* lv = new G4LogicalVolume(solidX, scintMat,
                name + "_X_" + std::to_string(i) + "_LV");
            lv->SetVisAttributes(new G4VisAttributes(G4Colour(0.3, 0.5, 0.9, 0.9)));
            new G4PVPlacement(nullptr, G4ThreeVector(off, 0, zX), lv,
                name + "_X_" + std::to_string(i), motherLV,
                false, xBase + xIdx, checkOverlaps);
            layerLVs_.push_back(lv);
            xIdx++;
        } else {
            double rowOff = 0.5 * pitch;
            auto* lv1 = new G4LogicalVolume(solidX, scintMat,
                name + "_X1_" + std::to_string(i) + "_LV");
            lv1->SetVisAttributes(new G4VisAttributes(G4Colour(0.2, 0.8, 0.3, 0.9)));
            new G4PVPlacement(nullptr, G4ThreeVector(off, 0, zX), lv1,
                name + "_X1_" + std::to_string(i), motherLV,
                false, xBase + xIdx, checkOverlaps);
            layerLVs_.push_back(lv1); xIdx++;

            auto* lv2 = new G4LogicalVolume(
                new G4Trd(name + "_downX", 0*mm, base/2, stripLength/2, stripLength/2, height/2),
                scintMat, name + "_X2_" + std::to_string(i) + "_LV");
            lv2->SetVisAttributes(new G4VisAttributes(G4Colour(0.3, 0.5, 0.9, 0.9)));
            new G4PVPlacement(nullptr, G4ThreeVector(off + rowOff, 0, zX), lv2,
                name + "_X2_" + std::to_string(i), motherLV,
                false, xBase + xIdx, checkOverlaps);
            layerLVs_.push_back(lv2); xIdx++;
        }
    }

    if (!isRect) {
        double rowOff = 0.5 * pitch;
        double offExtra = (cIdx + 1.0) * pitch;
        auto* lvExtra = new G4LogicalVolume(solidX, scintMat, name + "_X_extra_LV");
        lvExtra->SetVisAttributes(new G4VisAttributes(G4Colour(0.2, 0.8, 0.3, 0.9)));
        new G4PVPlacement(nullptr, G4ThreeVector(offExtra, 0, zX), lvExtra,
            name + "_X_extra", motherLV, false, xBase + xIdx, checkOverlaps);
        layerLVs_.push_back(lvExtra); xIdx++;
    }

    G4cout << "[DetectorConstruction]   Scint " << name
           << "  zY=[" << (zY - height/2)/mm << "," << (zY + height/2)/mm << "] mm"
           << "  zX=[" << (zX - height/2)/mm << "," << (zX + height/2)/mm << "] mm"
           << "  base=" << base/mm << "mm h=" << height/mm
           << "mm  shape=" << stripShape
           << "  strips=" << (isRect ? nPerRow : nPerRow*2) << G4endl;
}

void DetectorConstruction::ConstructSDandField() {
    auto* sdMan = G4SDManager::GetSDMpointer();
    auto* sd = new ScintillatorSD("ScintSD", "HitsCollection");
    sdMan->AddNewDetector(sd);
    for (auto* lv : layerLVs_) SetSensitiveDetector(lv, sd);
}
