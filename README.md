# HasanToneSuite

JUCE-based audio plugin suite for guitar processing.

## DSP Chain (V1)

```
Input -> Gate -> Amp -> EQ -> Cab -> Delay -> Reverb -> Output
```

## Current Status

### ✅ Implemented
- Noise Gate with full parameter control
- APVTS parameter system
- GUI with slider controls
- Stereo audio pass-through
- VST3 + Standalone formats

### 🔜 Coming Soon
- Amp Simulator
- 3-Band EQ
- Cabinet Simulation
- Delay
- Reverb

## Build Requirements

- CMake 3.15+
- Visual Studio 2022 (Windows)
- JUCE 7+ (included)

## Quick Start

### 1. Configure

```powershell
cd "C:\Users\Hasan Badem\HasanToneSuite"
cmake --preset vs2022-windows
```

### 2. Build

```powershell
# Release build
cmake --build build --config Release

# Debug build
cmake --build build --config Debug
```

### 3. Output

- **VST3**: `build/HasanToneSuite_artefacts/Release/VST3/HasanToneSuite.vst3`
- **Standalone**: `build/HasanToneSuite_artefacts/Release/Standalone/HasanToneSuite.exe`

## REAPER Setup

1. Open REAPER
2. Go to `Options > Preferences > Plug-ins > VST3`
3. Add path: `C:\Users\Hasan Badem\HasanToneSuite\build\HasanToneSuite_artefacts\Release\VST3`
4. Click "Re-scan" or restart REAPER
5. Insert on track: `Hasan Badem > HasanToneSuite`

## Plugin Parameters

### Noise Gate
| Parameter | Range | Default | Description |
|-----------|-------|---------|-------------|
| Threshold | -80 to 0 dB | -40 dB | Gate opening threshold |
| Range | 0 to 100% | 100% | Gating intensity |
| Attack | 0.001 to 0.1 s | 0.005 s | How fast gate opens |
| Release | 0.01 to 1.0 s | 0.1 s | How fast gate closes |

## Project Structure

```
HasanToneSuite/
├── CMakeLists.txt              # Main build configuration
├── CMakePresets.json           # VS build presets
├── README.md                   # This file
├── .gitignore                  # Git ignore rules
├── source/
│   ├── core/
│   │   ├── PluginProcessor.h/cpp   # Audio processing + APVTS
│   │   └── PluginWrapper.cpp       # Standalone entry point
│   ├── dsp/
│   │   ├── DspChain.h              # DSP chain orchestrator
│   │   └── NoiseGate.h             # Noise gate module
│   └── gui/
│       └── PluginEditor.h/cpp      # Plugin GUI
└── binary_data/                    # Assets (future)
└── JUCE/                           # JUCE framework
```

## Architecture Notes

- **Real-time safe DSP**: All processing is block-based, no allocations in audio thread
- **APVTS**: AudioProcessorValueTreeState handles parameter automation and persistence
- **Modular design**: Each DSP module is independent and swappable
- **Expandable**: New modules plug into the DspChain easily

## Next Steps

1. ✅ Noise Gate - Complete
2. 🔲 Amp Simulator - Next
3. 🔲 3-Band EQ
4. 🔲 Cabinet IR loader
5. 🔲 Delay
6. 🔲 Reverb
