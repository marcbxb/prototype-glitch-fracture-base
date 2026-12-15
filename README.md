prototype-glitch-fracture-base
made by: Marcus Morais(marcbxb,marcbmorais) / Alec Munteanu(jagsh3mash)
# prototype-glitch-fracture-base

## Project Overview

Prototype Glitch Fracture Base is a stereo audio effect developed as part of an Audio Software Engineering group project.

Built using the course's Klang/JUCE MyEffect template, the project explores digital signal processing (DSP) through audio buffering, sample repetition, filtering and delay.

The project takes inspiration from [Glitchmachines Fracture](https://glitchmachines.com/products/fracture/), focusing on developing an original glitch audio effect using DSP techniques covered throughout the course.

## Project Objectives

The main objective is to capture a short section of incoming audio, repeat it and blend the processed signal with the original audio.

The secondary objective is to manipulate the captured audio using a low-pass filter and echo, creating rhythmic and experimental glitch effects.

## Planned Features

- Stereo audio processing
- Audio capture buffer
- Adjustable slice length
- Sample repetition and looping
- Dry/Wet mixing
- Low-pass filtering
- Adjustable filter cutoff
- Single-tap stereo echo
- Adjustable echo time and level
- Real-time audio analysis

## Signal Flow

**Stereo Input → Capture Buffer → Slice Repetition → Low-Pass Filter → Echo → Dry/Wet Mix → Stereo Output**

The original dry signal is routed directly to the Dry/Wet mixing stage.

## Development Responsibilities

### Developer 1: Buffer and Signal Processing

- Stereo audio capture
- Sample storage and playback
- Slice length control
- Capture control
- Dry/Wet mixing
- Stereo alignment
- Buffer testing and integration

### Developer 2: Filter and Echo

- Stereo low-pass filter
- Filter cutoff control
- Single-tap stereo echo
- Echo time and level controls
- Filter and echo integration
- Sample rate and audio testing

Both developers are responsible for integration, testing, documentation and the final project submission.

## Development Framework

The project uses MyEffect, a DSP development and prototyping platform for building audio effects as standalone applications, VST3 plugins and, on macOS, Audio Units.

MyEffect provides a compact audio-plugin template, allowing development to concentrate on audio and signal processing rather than repeatedly implementing device, host, interface and plugin-format boilerplate.

The recommended starting point is the four files in `Source`.

The `Framework` layer handles JUCE integration, parameter controls, test-file playback, audio devices and live analysis.

The complete framework implementation is included and may be inspected, extended or replaced when additional functionality is required.

## Project Structure

| Directory / File | Purpose |
|---|---|
| `Source/` | Main effect implementation |
| `Source/EffectPlugin.h` | Persistent DSP state and declarations |
| `Source/EffectPlugin.cpp` | Audio processing and parameters |
| `Framework/` | JUCE integration and supporting functionality |
| `Projects/` | IDE project and workspace files |
| `Tests/` | Audio files for testing |
| `Build/` | Generated binaries and intermediate files |

## Open the Project

- Visual Studio: `Projects/MyEffect.sln`
- Xcode: `Projects/MyEffect.xcodeproj`
- Visual Studio Code: `Projects/MyEffect.code-workspace`

The VS Code workspace uses `CMakePresets.json`.

Install CMake 3.25 or newer and Ninja. On macOS, also install Xcode and select it with `xcode-select`.

The presets use Ninja Multi-Config so Debug and Release share a build tree and the requested configuration is respected on every platform.

From a terminal:

```text
cmake --preset development
cmake --build --preset development-debug
cmake --build --preset development-release
```

If `Build/CMake` was configured with another generator, delete that generated directory and configure again. JUCE also caches its helper generator.

On macOS, the standalone app, VST3 and AU bundles are written to `Build/Products/Debug` or `Build/Products/Release`. VST3 bundles are located in the `VST3` subdirectory.

All generated binaries and intermediate files belong under `Build`. It is safe to close the IDE and delete that directory to force a clean build.

## Test and Analyse the Effect

Run the Standalone target.

Its lower toolbar selects audio from `Tests` and provides playback, bypass and audio-device controls.

The analysis panel displays the processed output as an oscilloscope, spectrum or sonogram.

The same DSP code can then be built as VST3 or AU for testing in a host.

### Testing Objectives

- Verify audio capture and sample repetition.
- Check playback across multiple processing blocks.
- Ensure left and right channels remain aligned.
- Test the Dry/Wet control at 0% and 100%.
- Verify the low-pass filter response.
- Test echo timing at 44.1 kHz and 48 kHz.
- Identify unwanted clicks, distortion and processing errors.

The included `Tests/drumpattern.wav` file can be used for rhythmic testing.

## Development Roadmap

- [x] Implement stereo capture buffer
- [x] Implement sample repetition
- [x] Add Capture and Slice Length controls
- [x] Implement Dry/Wet mixing
- [x] Implement stereo low-pass filter
- [x] Implement stereo echo
- [x] Integrate DSP components
- [x] Test and debug the standalone application
- [x] Test plugin in a compatible audio host
- [x] Complete project documentation

## Potential Future Improvements

- LFO modulation - made it x 
- Slice boundary smoothing - made it x
- Multi-tap delay
- Ping-pong delay
- Feedback control
- Distortion and saturation - made it x

These features are optional extensions beyond the initial project scope.

## Technologies

- C++
- JUCE
- Klang DSP
- CMake
- Ninja
- VST3
- Audio Units

## References

- [Glitchmachines Fracture](https://glitchmachines.com/products/fracture/)
- [JUCE Framework](https://juce.com/)
- Course-provided MyEffect template
- Course-provided Klang DSP examples

## Project Status

**Academic project | Prototype | In development**

Developed for educational purposes as part of an Audio Software Engineering course.

The project is an independent educational implementation inspired by glitch audio processing techniques and is not affiliated with Glitchmachines.

