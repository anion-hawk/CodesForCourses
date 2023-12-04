#!/usr/bin/bash

DATARATE=(1)
DROPRATE=(-2 -3 -4 -5 -6)

file_path="data/"
rm -rf "$file_path"
mkdir -p "$file_path"

./ns3 build

echo "DataRate"
for data in "${DATARATE[@]}"
do
    ./ns3 run "scratch/1905070.cc --dataRate=true" #--bottleneckDataRate=$data --tcp2=ns3::TcpWestwoodPlus --outfile=newReno_Westwood_datarate.dat"    
done

# echo "PacketLoss"
# for data in "${DROPRATE[@]}"
# do
#     ./ns3 run "scratch/1905070.cc --dataRate=false --logPacketLossRate=$data --tcp2=ns3::TcpWestwoodPlus --outfile=newReno_Westwood_packetloss.dat"    
# done
