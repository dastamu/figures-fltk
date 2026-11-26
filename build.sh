#!/usr/bin/env bash

printf "Building...\n";

start=$(date +%s.%N)

g++ -std=c++11 main.cpp -o figures $(fltk-config --cxxflags --ldflags)
# g++ -std=c++14 main.cpp -o figures $(fltk-config --cxxflags --ldflags)
# g++ -std=c++17 main.cpp -o figures $(fltk-config --cxxflags --ldflags)
# g++ -std=c++20 main.cpp -o figures $(fltk-config --cxxflags --ldflags)
# g++ -std=c++23 main.cpp -o figures $(fltk-config --cxxflags --ldflags)
# g++ -std=c++26 main.cpp -o figures $(fltk-config --cxxflags --ldflags)

koniec=$(date +%s.%N)
czas=$(awk -v s="$start" -v k="$koniec" 'BEGIN { printf "%.3f", k - s }')
echo "Build time: ${czas} s" >&2
