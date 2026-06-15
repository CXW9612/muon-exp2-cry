# muon-exp2-cry

Geant4 simulation of cosmic-ray muon detection with G4Trd triangular scintillator strips.

## Quick Start (INPAC Cluster)

```bash
git clone git@github.com:CXW9612/muon-exp2-cry.git
cd muon-exp2-cry
source setup.sh
mkdir build && cd build
cmake .. && make -j8
./muon_exp2 ../macros/run_vacuum_100ev.json     # QT_QPA_PLATFORM=offscreen if no display
```
