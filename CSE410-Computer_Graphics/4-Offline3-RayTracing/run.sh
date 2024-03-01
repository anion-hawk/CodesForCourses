#! /bin/bash

g++ "$1" -o demo -lglut -lGLU -lGL -O3
./demo