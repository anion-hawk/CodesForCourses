#!/bin/bash


SIMULATION_SCRIPT="main.cpp"

# Check if the simulation script exists
if [ ! -f "$SIMULATION_SCRIPT" ]; then
	echo "Error: $SIMULATION_SCRIPT not found!"
	exit 1
fi

# Run the simulation and log the output
clear
echo "Running simulation..."
g++ -O10 -o simulation $SIMULATION_SCRIPT
./simulation > simulation.log
rm -f simulation