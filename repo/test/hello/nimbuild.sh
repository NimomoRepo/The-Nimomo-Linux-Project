#!/bin/sh -e
. variable
mkdir -p "/tmp/nimpkg/$name"
cd "/tmp/nimpkg/$name"
git clone "$source"
cd "$name"
mkdir build
cd build
cmake ..
cmake --build . --target fastfetch -j12
sudo cmake --install build
