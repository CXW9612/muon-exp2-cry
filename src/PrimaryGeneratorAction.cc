#include "PrimaryGeneratorAction.hh"
#include "CRYPrimaryGenerator.hh"
#include "ConfigManager.hh"

#include <G4Event.hh>
#include <G4ParticleTable.hh>
#include <G4SystemOfUnits.hh>
#include <G4ThreeVector.hh>
#include <Randomize.hh>
#include <sstream>

PrimaryGeneratorAction::PrimaryGeneratorAction()
    : fParticleGun(nullptr), fCRYGenerator(nullptr)
{
    const auto& gen = fConfig.Generator();
    fMode = gen.type;

    if (fMode == "cry") {
        // Build CRY setup string from config
        std::ostringstream ss;
        ss << "date " << gen.cry_date << " "
           << "altitude "   << gen.cry_altitude << " "
           << "latitude "   << gen.cry_latitude << " "
           << "nParticlesMin " << gen.cry_nParticlesMin << " "
           << "nParticlesMax " << gen.cry_nParticlesMax << " "
           << "returnMuons "   << gen.cry_returnMuons << " "
           << "returnElectrons " << gen.cry_returnElectrons << " "
           << "returnProtons " << gen.cry_returnProtons << " "
           << "returnNeutrons " << gen.cry_returnNeutrons << " "
           << "returnGammas "  << gen.cry_returnGammas << " "
           << "returnPions "   << gen.cry_returnPions << " "
           << "returnKaons "   << gen.cry_returnKaons << " "
           << "subboxLength "  << gen.cry_subboxLength;
        fCRYGenerator = new CRYPrimaryGenerator(ss.str());
        G4cout << "[PrimaryGenerator] Using CRY generator" << G4endl;
    } else {
        fParticleGun = new G4ParticleGun(1);
        G4cout << "[PrimaryGenerator] Using particle gun" << G4endl;
    }
}

PrimaryGeneratorAction::~PrimaryGeneratorAction()
{
    delete fParticleGun;
    delete fCRYGenerator;
}

void PrimaryGeneratorAction::GeneratePrimaries(G4Event* event)
{
    if (fMode == "cry") {
        fCRYGenerator->GeneratePrimaries(event);
        return;
    }

    // Default: particle gun
    const auto& gen = fConfig.Generator();

    auto particleTable = G4ParticleTable::GetParticleTable();
    auto particle = particleTable->FindParticle(gen.particle);
    if (!particle) {
        G4cerr << "[Generator] Particle not found: " << gen.particle << G4endl;
        return;
    }

    fParticleGun->SetParticleDefinition(particle);
    fParticleGun->SetParticleEnergy(gen.energy * GeV);

    // XY randomisation within [-gun_xy_half, +gun_xy_half]
    double x = gen.position[0];
    double y = gen.position[1];
    if (gen.gun_xy_half > 0.0) {
        x += (G4UniformRand() * 2.0 - 1.0) * gen.gun_xy_half;
        y += (G4UniformRand() * 2.0 - 1.0) * gen.gun_xy_half;
    }
    fParticleGun->SetParticlePosition(G4ThreeVector(
        x*cm, y*cm, gen.position[2]*cm));

    G4ThreeVector dir(gen.direction[0], gen.direction[1], gen.direction[2]);
    fParticleGun->SetParticleMomentumDirection(dir.unit());

    fParticleGun->GeneratePrimaryVertex(event);
}
