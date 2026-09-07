#include "ConfigManager.hh"
#include <fstream>
#include <iostream>

ConfigManager fConfig;

bool ConfigManager::LoadConfig(const std::string& path) {
    std::ifstream file(path);
    if (!file.is_open()) {
        std::cerr << "[ConfigManager] Cannot open: " << path << std::endl;
        return false;
    }
    try {
        json j;
        file >> j;
        ParseConfig(j);
        std::cout << "[ConfigManager] Loaded: " << path << std::endl;
        return true;
    } catch (const std::exception& e) {
        std::cerr << "[ConfigManager] JSON parse error: " << e.what() << std::endl;
        return false;
    }
}

void ConfigManager::ParseConfig(const json& j) {
    if (j.contains("simulation")) {
        auto& s = j["simulation"];
        if (s.contains("numberOfEvents")) globalConfig_.simulation.numberOfEvents = s["numberOfEvents"];
        if (s.contains("randomSeed"))     globalConfig_.simulation.randomSeed = s["randomSeed"];
        if (s.contains("verboseLevel"))   globalConfig_.simulation.verboseLevel = s["verboseLevel"];
        if (s.contains("outputFileName")) globalConfig_.simulation.outputFileName = s["outputFileName"];
        if (s.contains("interactive"))    globalConfig_.simulation.interactive_mode = s["interactive"];
    }
    if (j.contains("world")) {
        auto& w = j["world"];
        if (w.contains("size"))     globalConfig_.world.size = w["size"].get<std::vector<double>>();
        if (w.contains("material")) globalConfig_.world.material = w["material"];
    }
    if (j.contains("layer")) {
        auto& l = j["layer"];
        if (l.contains("n_plates"))         globalConfig_.layer.n_plates = l["n_plates"];
        if (l.contains("plate_thickness"))  globalConfig_.layer.plate_thickness = l["plate_thickness"];
        if (l.contains("gap"))              globalConfig_.layer.gap = l["gap"].get<std::vector<double>>();
        if (l.contains("leg"))              globalConfig_.layer.leg = l["leg"].get<std::vector<double>>();
        if (l.contains("length"))           globalConfig_.layer.length = l["length"].get<std::vector<double>>();
        if (l.contains("strip_gap"))        globalConfig_.layer.strip_gap = l["strip_gap"];
        if (l.contains("strip_height"))    globalConfig_.layer.strip_height = l["strip_height"];
        if (l.contains("strip_shape"))      globalConfig_.layer.strip_shape = l["strip_shape"];
        if (l.contains("is_scintillator")) {
            auto& is = l["is_scintillator"];
            globalConfig_.layer.is_scintillator.clear();
            for (auto& v : is) globalConfig_.layer.is_scintillator.push_back(v.get<bool>());
        }
    }
    if (j.contains("target")) {
        auto& t = j["target"];
        if (t.contains("material"))          globalConfig_.target.material = t["material"];
        if (t.contains("size"))              globalConfig_.target.size = t["size"].get<std::vector<double>>();
    }
    if (j.contains("shield")) {
        auto& s = j["shield"];
        if (s.contains("enabled"))      globalConfig_.shield.enabled = s["enabled"];
        if (s.contains("material"))     globalConfig_.shield.material = s["material"];
        if (s.contains("thickness"))    globalConfig_.shield.thickness = s["thickness"];
    }
    if (j.contains("physics")) {
        auto& p = j["physics"];
        if (p.contains("list"))         globalConfig_.physics.list = p["list"];
        if (p.contains("bias_enabled")) globalConfig_.physics.bias_enabled = p["bias_enabled"];
        if (p.contains("bias_factor"))  globalConfig_.physics.bias_factor = p["bias_factor"];
        if (p.contains("enable_trident")) globalConfig_.physics.enable_trident = p["enable_trident"];
    }
    if (j.contains("generator")) {
        auto& g = j["generator"];
        if (g.contains("type"))      globalConfig_.generator.type = g["type"];
        if (g.contains("particle"))  globalConfig_.generator.particle = g["particle"];
        if (g.contains("energy"))    globalConfig_.generator.energy = g["energy"];
        if (g.contains("position"))  globalConfig_.generator.position = g["position"].get<std::vector<double>>();
        if (g.contains("direction")) globalConfig_.generator.direction = g["direction"].get<std::vector<double>>();
        if (g.contains("gun_xy_half")) globalConfig_.generator.gun_xy_half = g["gun_xy_half"];
        // CRY
        if (g.contains("cry_date"))          globalConfig_.generator.cry_date = g["cry_date"];
        if (g.contains("cry_altitude"))      globalConfig_.generator.cry_altitude = g["cry_altitude"];
        if (g.contains("cry_latitude"))      globalConfig_.generator.cry_latitude = g["cry_latitude"];
        if (g.contains("cry_nParticlesMin")) globalConfig_.generator.cry_nParticlesMin = g["cry_nParticlesMin"];
        if (g.contains("cry_nParticlesMax")) globalConfig_.generator.cry_nParticlesMax = g["cry_nParticlesMax"];
        if (g.contains("cry_returnMuons"))   globalConfig_.generator.cry_returnMuons = g["cry_returnMuons"];
        if (g.contains("cry_returnElectrons")) globalConfig_.generator.cry_returnElectrons = g["cry_returnElectrons"];
        if (g.contains("cry_returnProtons")) globalConfig_.generator.cry_returnProtons = g["cry_returnProtons"];
        if (g.contains("cry_returnNeutrons")) globalConfig_.generator.cry_returnNeutrons = g["cry_returnNeutrons"];
        if (g.contains("cry_returnGammas"))  globalConfig_.generator.cry_returnGammas = g["cry_returnGammas"];
        if (g.contains("cry_returnPions"))   globalConfig_.generator.cry_returnPions = g["cry_returnPions"];
        if (g.contains("cry_returnKaons"))   globalConfig_.generator.cry_returnKaons = g["cry_returnKaons"];
        if (g.contains("cry_subboxLength"))  globalConfig_.generator.cry_subboxLength = g["cry_subboxLength"];
        if (g.contains("cry_z_offset"))    globalConfig_.generator.cry_z_offset = g["cry_z_offset"];
    }
}
