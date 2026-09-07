#ifndef MUONEXP2_DETECTORCONSTRUCTION_HH
#define MUONEXP2_DETECTORCONSTRUCTION_HH

#include <G4VUserDetectorConstruction.hh>
#include <G4Material.hh>
#include <G4String.hh>
#include <vector>

class G4LogicalVolume;
class G4VPhysicalVolume;

class DetectorConstruction : public G4VUserDetectorConstruction {
public:
    DetectorConstruction();
    virtual ~DetectorConstruction();
    virtual G4VPhysicalVolume* Construct() override;
    virtual void ConstructSDandField() override;

private:
    G4VPhysicalVolume* worldPhys_ = nullptr;
    std::vector<G4LogicalVolume*> layerLVs_;

    // Build one scintillator double-layer (Y lower + X upper)
    void BuildScintillatorDoubleLayer(
        G4LogicalVolume* motherLV, G4Material* scintMat,
        const G4String& name, double zTop,
        int layerId, double stripLength, double leg, double stripGap, double stripHeight,
        const std::string& stripShape);
};

// Inline helper
template<typename T>
static T getCfg(const std::vector<T>& v, int i, T d) {
    return (i >= 0 && i < (int)v.size()) ? v[i] : d;
}

#endif
