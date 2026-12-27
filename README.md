# S1 Stereo Imager (independent implementation)

A JUCE-based VST3/Standalone stereo width processor prototype for Windows x64.
This is an independent implementation inspired by common stereo-imaging controls;
it is not Waves software and does not contain Waves source code, assets, or presets.

## Build on Windows 10/11 x64
1. Install Visual Studio 2022 with the **Desktop development with C++** workload.
2. Install CMake 3.22+ and Git.
3. Open an x64 Developer PowerShell in this folder.
4. Run:
   ```powershell
   cmake -B build -S . -G "Visual Studio 17 2022" -A x64
   cmake --build build --config Release
   ```
5. The VST3 bundle is produced under `build\S1StereoImager_artefacts\Release\VST3\`.
6. Copy the `.vst3` bundle to `C:\Program Files\Common Files\VST3\`, then rescan plugins in your DAW.

## Important
- This source project is supplied; a compiled Windows installer (.exe) is not included.
- JUCE is fetched from its official Git repository during CMake configuration.
- DSP is a starting point and needs listening tests, metering, oversampling/denormal review,
  parameter smoothing, mono handling tests, and validation in target DAWs before release.
- The GUI is an original dark control panel, not an exact reproduction of Waves artwork.

## One-click Windows build via GitHub Actions
1. Create a GitHub repository and upload the contents of this folder.
2. Open the repository's **Actions** tab.
3. Enable workflows if GitHub asks.
4. Run **Build Windows VST3 and installer** using **Run workflow** (or push to `main`).
5. When complete, open the workflow run and download the artifact named
   `S1-Stereo-Imager-Windows-x64`. It contains the VST3 and setup EXE.

The installer is built on a Windows Server 2022 runner using Visual Studio 2022
and Inno Setup. The installer writes the plugin into the standard system VST3 folder.
