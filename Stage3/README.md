# Stage 3 — Parallel Ray Tracing

Derived from the Assignment 2 Atomic snapshot. The original snapshots are unchanged. Both executables use identical scene, per-pixel seeds, 10 samples per pixel and maximum depth 20. Only the parallel build enables OpenMP. Timing excludes scene construction, image allocation and PPM output; it includes rendering and the pixel counter.

## Build (GCC with OpenMP)
Run inside Stage3:
```sh
g++ -std=c++17 -O3 main.cc -o serial
g++ -std=c++17 -O3 -fopenmp main.cc -o parallel
```
On Windows use .exe suffixes. On macOS use an installed OpenMP-capable GCC (e.g. the versioned Homebrew g++ executable), not Apple Clang with these flags.

## Smoke test
```sh
python benchmark.py --serial ./serial --parallel ./parallel --widths 32 --threads 1 2 --repeats 1 --output smoke.csv
```
Use python3 if required. On Windows pass serial.exe and parallel.exe.

## Full benchmark
```sh
python benchmark.py --serial ./serial --parallel ./parallel --output results.csv
```
Defaults: widths 200, 400, 800; 1, 2, 4, 8 threads; static, dynamic and guided; five repeats. Use --threads to select supported counts. CSV output must be a new filename. The script checks completed pixels, actual team size, image dimensions and SHA-256 equality against the matched serial image on the same machine. Record CPU model, OS, compiler version, flags and power settings separately. Compare mean serial time with mean parallel time for the same width; speedup = serial/parallel, efficiency = speedup/actual threads. Do not mix machines or historical Assignment 2 timings into the matched baseline.

No measured results are included yet.
