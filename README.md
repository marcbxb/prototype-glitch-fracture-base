<h1 align="center">🎛️ Prototype Glitch Fracture</h1>
<p align="center"><b>A stereo glitch multi-effect plugin built in C++</b></p>

<p align="center">
  <img src="https://img.shields.io/badge/C++-00599C?style=for-the-badge&logo=cplusplus&logoColor=white" />
  <img src="https://img.shields.io/badge/JUCE-8DC63F?style=for-the-badge" />
  <img src="https://img.shields.io/badge/Klang_DSP-111111?style=for-the-badge" />
  <img src="https://img.shields.io/badge/VST3-CC0000?style=for-the-badge" />
  <img src="https://img.shields.io/badge/AU-999999?style=for-the-badge&logo=apple&logoColor=white" />
  <img src="https://img.shields.io/badge/CMake-064F8C?style=for-the-badge&logo=cmake&logoColor=white" />
</p>

<p align="center">
  Made by <a href="https://github.com/marcbxb"><b>Marcus Morais</b></a> & <a href="https://github.com/jagsh3mash"><b>Alec Munteanu</b></a><br/>
  Audio Software Engineering · Pointblank Music School
</p>

---

## 🎧 What it does

It captures a slice of incoming audio, **repeats it as a stutter**, then runs it through a **modulated filter**, **saturation** and **echo** before blending it back with the dry signal.

Inspired by [Glitchmachines Fracture](https://glitchmachines.com/products/fracture/), with an original implementation built on DSP techniques from the course.

<img width="361" height="275" alt="Glitch X" src="https://github.com/user-attachments/assets/42158f94-dc61-4dcf-8af0-9e006b294251" />

-->

## 🔀 Signal flow

```
Stereo In ─┬─► Capture Buffer ─► Slice Repeat ─► Filter (LFO) ─► Drive ─► Echo ─┐
           │                                                                    ├─► Dry/Wet ─► Stereo Out
           └────────────────────────────── Dry ─────────────────────────────────┘
```

## 🎚️ Controls

| Section | Control | Range | Built by |
|---|---|---|---|
| **Glitch** | Slice Length | 0.05 – 1 s | Alec |
| | Repeats | 1 – 16 | Alec |
| | Dry/Wet | 0 – 100% | Alec |
| **Filter** | Cutoff | 20 Hz – 20 kHz | Marcus |
| | Type | Low-Pass / High-Pass / Band-Pass | Marcus |
| | Resonance | 0.707 – 5 | Marcus |
| **Modulation** | LFO Rate | 0.05 – 10 Hz | Marcus |
| | LFO Depth | 0 – 0.9 | Marcus |
| **Distortion** | Drive (tanh soft clip) | 1 – 10 | Marcus |
| **Echo** | Echo Time | 0.01 – 1 s | Marcus |
| | Echo Level | 0 – 1 | Marcus |

## 💾 Presets

- **Clean**: subtle repeats with an open filter
- **Dark Echo**: low cutoff, resonant sweep, long echo, warm drive
- **Stutter**: short slices, fully wet, fast LFO, heavy drive

## 🛠️ Build it

**Requirements:** CMake 3.25+ and Ninja (on macOS you also need Xcode)

```bash
cmake --preset development
cmake --build --preset development-release
```

Or open a project file directly:
- **Visual Studio:** `Projects/MyEffect.sln`
- **Xcode:** `Projects/MyEffect.xcodeproj`
- **VS Code:** `Projects/MyEffect.code-workspace`

Builds go to `Build/Products/Release` (Standalone, VST3 and AU on macOS). To do a clean rebuild, delete `Build/`.

## 🧪 Test it

1. Run the **Standalone** target.
2. In the bottom toolbar, pick a file from `Tests/` (try `drumpattern.wav` 🥁).
3. Watch the result on the oscilloscope, spectrum or sonogram.
4. Load the VST3 into your DAW.

## 📁 Project structure

| Path | What's inside |
|---|---|
| `Source/EffectPlugin.cpp` | DSP processing, parameters and presets |
| `Source/EffectPlugin.h` | DSP state (buffers, filters, LFO phase) |
| `Framework/` | JUCE / Klang integration (course-provided) |
| `Projects/` | IDE project files |
| `Tests/` | Test audio files |

## 🗺️ Roadmap

- [x] Stereo capture buffer and slice repetition
- [x] Dry/Wet mix
- [x] Multi-mode resonant filter (LP / HP / BP)
- [x] Stereo echo
- [x] LFO filter modulation
- [x] Soft-clip distortion
- [x] Slice boundary smoothing
- [x] Presets
- [ ] Echo feedback control
- [ ] Ping-pong / multi-tap delay
- [ ] Custom UI

## 📚 Credits

- Built on the course-provided **MyEffect** template (JUCE + Klang DSP)
- Inspired by [Glitchmachines Fracture](https://glitchmachines.com/products/fracture/)

> 🎓 This is an academic prototype made for the Audio Software Engineering course. It isn't affiliated with Glitchmachines.
