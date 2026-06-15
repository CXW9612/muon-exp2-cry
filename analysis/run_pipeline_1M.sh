#!/bin/bash
SIM="/lustre/collider/wuchonghao/muon_exp/simulation/muon_exp_1M_vacuum.root"
SLIM="${SIM/.root/_slim.root}"

echo "[pipeline] Waiting for 1M simulation..."
sleep 60
while true; do
    if [ -f "$SIM" ]; then
        s1=$(stat -c%s "$SIM" 2>/dev/null || echo 0)
        sleep 300
        s2=$(stat -c%s "$SIM" 2>/dev/null || echo 0)
        if [ "$s1" = "$s2" ] && [ "$s1" -gt 10000000 ]; then
            echo "[pipeline] Simulation done ($s1 bytes)"
            break
        fi
    fi
    sleep 300
done

source /cvmfs/sft.cern.ch/lcg/views/LCG_105/x86_64-centos7-gcc11-opt/setup.sh
cd /home/wuchonghao/muon_exp2_cry

echo "[pipeline] Running slim..."
root -l -q "analysis/slim_5layer.cxx(\"$SIM\", \"$SLIM\")" > analysis/slim_1M.log 2>&1
echo "[pipeline] Slim done"

echo "[pipeline] Running truth_reco..."
root -l -q "analysis/truth_reco.cxx(\"$SLIM\")" > analysis/truth_reco_1M.log 2>&1
echo "[pipeline] ALL DONE"
