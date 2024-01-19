#!/bin/bash

# Compile main.cpp
if g++ main.cpp -o raster; then
    # Compilation successful, run the executable

    # Loop over 5 folders
    for ((i=1; i<=5; i++))
    do
        folder="sample/$i"
        result_dir="output/$i"
        diff_dir="diff/$i"
        # Create the result directory
        mkdir -p "$diff_dir"
        echo "Running $folder"
        # Run the executable and store the result in the result directory
        ./raster "$folder/scene.txt" "$folder/config.txt" "$result_dir"
        # # Compare the result with the corresponding file
        # for file in "$result_dir"/*; do
        #     # Get the filename without the directory
        #     filename=$(basename "$file")
        #     # Compare the file with the corresponding file in sample folder
        #     diff -u "$file" "$folder/$filename" > "$diff_dir/$filename.diff"
        # done
        echo
        echo
    done
else
    # Compilation failed
    echo "Compilation failed."
fi