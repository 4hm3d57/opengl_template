#!/bin/bash

set -e

echo "Compiling..."

g++ -g src/*.cpp src/glad.c -Iinclude -lglfw -ldl -lGL -o main

echo "compilation successfull!"
