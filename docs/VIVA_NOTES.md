# Viva Notes — Aray & Sogdiana

- **Q1 (Priority Inversion):** Higher static priority on long-period tasks forces urgent short-period jobs to wait behind lengthy non-preempted CPU bursts, driving Task 1 miss rates up to 38.4% at high load.
- **Q2 (`vTaskDelayUntil`):** Prevents cumulative release-phase drift, but does not eliminate execution-time variability caused by preemptions or host OS contention.
- **Q3 (Windows Host Limits):** No hard WCET guarantees, no sub-millisecond hardware tick precision, and no bare-metal context-switch cycle counts.
