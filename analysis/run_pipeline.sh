#!/bin/bash
# Wait for 100k simulation to finish, then slim + truth_reco

SIM_FILE="/lustre/collider/wuchonghao/muon_exp/simulation/muon_exp_100k_vacuum_v2.root"
SLIM_FILE="${SIM_FILE/.root/_slim.root}"

# Wait for sim file to appear and stop growing
echo "[pipeline] Waiting for simulation..."
sleep 60
while true; do
    if [ -f "$SIM_FILE" ]; then
        size1=$(stat -c%s "$SIM_FILE" 2>/dev/null || echo 0)
        sleep 120
        size2=$(stat -c%s "$SIM_FILE" 2>/dev/null || echo 0)
        if [ "$size1" = "$size2" ] && [ "$size1" -gt 1000000 ]; then
            echo "[pipeline] Simulation done ($SIM_FILE, $size1 bytes)"
            break
        fi
    fi
    sleep 120
done

# Source ROOT env
source /cvmfs/sft.cern.ch/lcg/views/LCG_105/x86_64-centos7-gcc11-opt/setup.sh

# Run slim
cd /home/wuchonghao/muon_exp2_cry/analysis
echo "[pipeline] Running slim..."
root -l -q "slim_5layer.cxx(\"$SIM_FILE\", \"$SLIM_FILE\")" > slim.log 2>&1
echo "[pipeline] Slim done: $SLIM_FILE"

# Run truth_reco
echo "[pipeline] Running truth_reco..."
root -l -q "truth_reco.cxx(\"$SLIM_FILE\")" > truth_reco.log 2>&1
echo "[pipeline] truth_reco done"
echo "[pipeline] ALL DONE"
