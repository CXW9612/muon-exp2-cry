#!/bin/bash
cd /home/wuchonghao/muon_exp2_cry
source setup.sh
mkdir -p /lustre/collider/wuchonghao/muon_exp/simulation
QT_QPA_PLATFORM=offscreen ./build/muon_exp2 macros/run_100k_vacuum.json
echo "Done: exit code $?"
