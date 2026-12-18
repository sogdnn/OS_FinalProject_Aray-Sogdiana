# Project 01 — Real-Time Task Scheduling and Priority Analysis (FreeRTOS)

**Course:** Graduate Operating Systems  
**Authors:** Aray & Sogdiana  
**Platform:** FreeRTOS WIN32-MingW (MSYS2 UCRT64 / GCC)

## Overview
Complete repository for **Mini Project 01: Real-Time Task Scheduling and Priority Analysis**, investigating how static priorities, periodic task releases (`vTaskDelayUntil`), and CPU utilization shape response-time jitter and deadline misses. Includes:
- Tick-instrumented FreeRTOS C implementation (`src/main.c`, `include/FreeRTOSConfig.h`)
- Build automation (`Makefile`, `scripts/run_experiments.sh`)
- Light-mode interactive workbench (**ChronoRTOS Studio** in `web/rtos_demo_site.html`)
- Presentation & viva summary (`docs/VIVA_NOTES.md`)

## Controlled Experiment Matrix
- **Periodic Tasks:** Task 1 (50 ticks), Task 2 (100 ticks), Task 3 (200 ticks)
- **Priority Orders:** Short-Period-First / RMS (`T1 > T2 > T3`) vs. Inverted (`T3 > T2 > T1`)
- **Workload Regimes:** Low (~35%), Medium (~68%), High (~92%) CPU load proxy
- **Sample Size:** 100 releases per task x 3 repeated runs

## Quick Start (MSYS2 UCRT64 / GCC)
```bash
make
./build/rtos_project01 > results/trace_rms.csv
```
Or open `web/rtos_demo_site.html` in a browser to run the live interactive simulation and export CSV traces.

## Key Conclusions
1. **Priority Inversion:** Assigning higher static priority to longer-period tasks delays urgent jobs, raising Task 1 deadline-miss rates from `0.0%` (RMS) to `38.4%` at high load.
2. **Release Determinism:** `vTaskDelayUntil()` prevents cumulative release drift, but does not eliminate execution variability from preemptions or host scheduling noise.
3. **Windows Host Boundary:** A user-space WIN32-MingW port cannot establish hard WCET guarantees, sub-millisecond hardware tick precision, or bare-metal context-switch cycle counts.
