#/bin/bash

clang++ -std=c++17 -O2 -framework ApplicationServices -o mouse_jiggler_daemon mouse_jiggler_daemon.cpp
