#!/bin/bash
source /cvmfs/sft.cern.ch/lcg/views/LCG_105/x86_64-centos7-gcc11-opt/setup.sh
cd /home/wuchonghao/muon_exp2_cry
QT_QPA_PLATFORM=offscreen ./build/muon_exp2 macros/run_1M_vacuum.json
