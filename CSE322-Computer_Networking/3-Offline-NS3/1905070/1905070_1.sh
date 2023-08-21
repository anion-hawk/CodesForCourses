#!/usr/bin/bash

N_NODES=(20 40 60 80 100)
N_FLOW=(10 20 30 40 50)
PACKET_RATE=(100 200 300 400 500)
AREA_COVERAGE=(1 2 3 4 5)

file_path="scratch/static"
rm -rf "$file_path"
mkdir -p "$file_path"

node_out="$file_path/nodes.dat"
flow_out="$file_path/flow.dat"
rate_out="$file_path/rate.dat"
coverage_out="$file_path/coverage.dat"

./ns3 build

echo "Number of Nodes"
for n_node in "${N_NODES[@]}"
do
    echo -n -e $n_node$'\t' >> "$node_out"
    result=$(./ns3 run "scratch/static.cc --nNodes=$n_node" 2>&1)
    echo $result >> "$node_out"
done


echo "Number of Flows"
for n_flow in "${N_FLOW[@]}"
do
    echo -n -e $n_flow$'\t' >> "$flow_out"
    result=$(./ns3 run "scratch/static.cc --nFlows=$n_flow" 2>&1)
    echo $result >> "$flow_out"
done

echo "Packet Rate"
for packetRate in "${PACKET_RATE[@]}"
do
    echo -n -e $packetRate$'\t' >> "$rate_out"
    result=$(./ns3 run "scratch/static.cc --packetRate=$packetRate" 2>&1)
    echo $result >> "$rate_out"
done

echo "Coverage Area"
for area in "${AREA_COVERAGE[@]}"
do
    echo -n -e $area$'\t' >> "$coverage_out"
    result=$(./ns3 run "scratch/static.cc --coverageArea=$area" 2>&1)
    echo $result >> "$coverage_out"
done