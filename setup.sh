#!/bin/bash
# muon_exp2: Muon Trident with G4Trd right-triangle scintillators
# INPAC LCG_105 environment
source /cvmfs/sft.cern.ch/lcg/views/LCG_105/x86_64-centos7-gcc11-opt/setup.sh
export MUON_EXP2_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
echo "muon_exp2 environment loaded: $MUON_EXP2_DIR"
