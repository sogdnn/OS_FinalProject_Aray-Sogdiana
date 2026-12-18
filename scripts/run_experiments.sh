#!/usr/bin/env bash
set -euo pipefail

mkdir -p results
echo "Building FreeRTOS Project 01 (Aray & Sogdiana)..."
make
echo "Running 3 repetitions x 100 releases..."
./build/rtos_project01 > results/trace_output.csv
echo "Done. Output written to results/trace_output.csv"
