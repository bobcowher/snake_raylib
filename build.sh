#!/bin/bash

rm -f bin/main && echo "Application building for the first time..."

mkdir -p bin

bear -- g++ src/*.cpp -Iinclude -o bin/main \
  $(pkg-config --cflags --libs raylib) \
  -std=c++17

./bin/main

