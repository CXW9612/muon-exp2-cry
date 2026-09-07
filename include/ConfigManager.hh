#ifndef MUONEXP2_CONFIGMANAGER_HH
#define MUONEXP2_CONFIGMANAGER_HH

#include <string>
#include <vector>
#include <nlohmann/json.hpp>

using json = nlohmann::json;

struct SimulationConfig {
    int numberOfEvents = 1000;
    int randomSeed     = -1;
    int verboseLevel   = 0;
    std::string outputFileName = "muon_exp2.root";
    bool interactive_mode = false;
};

struct WorldConfig {
    std::vector<double> size     = {5.0, 5.0, 5.0};  // m
    std::string material          = "G4_AIR";
};

struct LayerConfig {
    int n_plates                      = 6;
    double plate_thickness            = 0.15;                              // cm (1.5 mm)
    std::vector<double> gap           = {22.5, 30.0, 22.5, 22.5, 22.5};  // cm, between plate tops
    std::vector<double> leg           = {2.0, 2.0, 2.0, 2.0, 2.0, 2.0}; // cm, triangle leg
    std::vector<double> length        = {130, 130, 130, 130, 140, 150};  // cm, strip length
    std::vector<bool> is_scintillator = {true, true, false, true, true, true};
    double strip_gap                  = 0.1;                              // cm, extra half-gap between triangle rows
    double strip_height              = 1.0;                              // cm
    std::string strip_shape          = "triangle";                      // "triangle" or "rectangle"
};

struct TargetConfig {
    std::string material        = "G4_Pb";
    std::vector<double> size    = {60.0, 60.0, 15.0};  // cm (x, y, z)
};

struct ShieldConfig {
    bool enabled        = true;
    std::string material = "G4_STAINLESS-STEEL";
    double thickness     = 5.0;                  // cm
};

struct PhysicsConfig {
    std::string list       = "FTFP_BERT";
    bool bias_enabled      = false;
    double bias_factor     = 1.0;
    std::string bias_process = "muToMuonPairProd";
    bool enable_trident    = false;   // muon trident (μ→μ μ⁺μ⁻) + e⁺e⁻ pair production
};

struct GeneratorConfig {
    std::string type       = "gun";
    std::string particle   = "mu-";
    double energy          = 10.0;        // GeV
    std::vector<double> position = {0.0, 0.0, 200.0};  // cm, above detector
    std::vector<double> direction = {0.0, 0.0, -1.0};  // downward
    double gun_xy_half      = 0.0;   // cm, XY uniform half-width (0=no spread)
    // ── CRY-specific ──
    std::string cry_date          = "4-24-2025";
    double cry_altitude           = 0.0;
    double cry_latitude           = 31.23;
    int cry_nParticlesMin         = 1;
    int cry_nParticlesMax         = 10;
    int cry_returnMuons           = 1;
    int cry_returnElectrons       = 0;
    int cry_returnProtons         = 0;
    int cry_returnNeutrons        = 0;
    int cry_returnGammas          = 0;
    int cry_returnPions           = 0;
    int cry_returnKaons           = 0;
    double cry_subboxLength       = 1.0;   // m
    double cry_z_offset          = 2.0;   // m
};

struct GlobalConfig {
    SimulationConfig simulation;
    WorldConfig      world;
    LayerConfig      layer;
    TargetConfig     target;
    ShieldConfig     shield;
    PhysicsConfig    physics;
    GeneratorConfig  generator;
};

class ConfigManager {
public:
    bool LoadConfig(const std::string& configFilePath);

    const GlobalConfig& GetConfig() const { return globalConfig_; }
    const SimulationConfig& Simulation() const { return globalConfig_.simulation; }
    const WorldConfig& World() const { return globalConfig_.world; }
    const LayerConfig& Layer() const { return globalConfig_.layer; }
    const TargetConfig& Target() const { return globalConfig_.target; }
    const ShieldConfig& Shield() const { return globalConfig_.shield; }
    const PhysicsConfig& Physics() const { return globalConfig_.physics; }
    const GeneratorConfig& Generator() const { return globalConfig_.generator; }

private:
    GlobalConfig globalConfig_;
    void ParseConfig(const json& config);
};

extern ConfigManager fConfig;

#endif
