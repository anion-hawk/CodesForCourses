#!/bin/bash


SIMULATION_SCRIPT="main.cpp"

# Check if the simulation script exists
if [ ! -f "$SIMULATION_SCRIPT" ]; then
	echo "Error: $SIMULATION_SCRIPT not found!"
	exit 1
fi

# Run the simulation and log the output
echo "Running simulation..."
g++ -o simulation $SIMULATION_SCRIPT
./simulation
rm -f simulation