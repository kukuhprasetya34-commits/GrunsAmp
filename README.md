# GrunsAmp

**Analog-style preamp & cab character plugin**  
By **Prase Audio Project**

Circuit-level model inspired by classic late-80s/90s solid-state amp sims.  
JFET input stage, Presence / Amp Drive, 8 Character switches, Lead / Normal / Bass range.

## Features

- Topology-based circuit model (MNA stages, finite-GBW op-amps, 2SK117 JFET)
- 8 Character switches: Mid-Boost I/II, Low Drive, Clean Amp, Bright, Vintage Tubes, Speaker Edge, Close Miking
- Side metal range switch: Lead / Normal / Bass
- Factory presets: **KC Favor**, **MB Cs Style**
- Quiet enough for tracking
- VST3 + Standalone (Windows build via GitHub Actions)

## Build

```bash
cmake -B build -G "Visual Studio 17 2022" -A x64
cmake --build build --config Release --parallel
```

Requires CMake 3.22+, C++17, JUCE 8 (fetched automatically).

## Legal

GrunsAmp is an original product of Prase Audio Project.  
It is **not** affiliated with Tech 21, SansAmp, or any third-party brand.

## License

All rights reserved © Prase Audio Project
