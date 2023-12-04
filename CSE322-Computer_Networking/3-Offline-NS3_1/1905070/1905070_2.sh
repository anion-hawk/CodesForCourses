#!/usr/bin/bash

N_NODES=(20 40 60 80 100)
N_FLOW=(10 20 30 40 50)
PACKET_RATE=(100 200 300 400 500)
NODE_SPEED=(5 10 15 20 25)

file_path="scratch/mobile"
rm -rf $file_path
mkdir $file_path

node_out=$file_path"/nodes.dat"
flow_out=$file_path"/flow.dat"
rate_out=$file_path"/rate.dat"
speed_out=$file_path"/speed.dat"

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

echo "Node Speed"
for speed in "${NODE_SPEED[@]}"
do
    echo -n -e $speed$'\t' >> "$speed_out"
    result=$(./ns3 run "scratch/static.cc --nodeSpeed=$speed" 2>&1)
    echo $result >> "$speed_out"
done