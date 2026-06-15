#!/bin/bash
cd /home/wuchonghao/muon_exp2_cry
source setup.sh
python3 analysis/analyze.py /lustre/collider/wuchonghao/muon_exp/simulation/muon_exp_100k_vacuum.root > analysis/analyze_100k_vacuum.txt 2>&1
