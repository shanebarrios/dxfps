## Building

### Prerequisites
You will need:
- Windows 10/11
- Visual Studio 2022 or 2026, with the "Desktop development with C++" workload (see [here](https://visualstudio.microsoft.com/downloads/)), including these components:
    - Windows SDK
    - C++ CMake tools for Windows
    - vcpkg package manager
- A Shader Model 6.6 compatible GPU, such as NVIDIA RTX 20 series and above, GTX 16 series, and AMD RX 6000 series and above. The drivers might need to be updated.

### Steps

1. Enable **Developer Mode**. See [here](https://learn.microsoft.com/en-us/windows/advanced-settings/developer-mode).

2. Open **x64 Native Tools Command Prompt for VS**.

3. Go to the repository root.

4. Run
   ```
   cmake --preset Release
   cmake --build Build
   ```

5. Run the asset converter, populating the `AssetsExport/` folder.
   ```
   cd Build
   AssetConverter.exe
   ```
   Make sure you are in the `Build` directory! This won't work otherwise (should probably change this in the future).

6. Run the demo.
   ```
   App.exe
   ```

## Relevant Code

For this project, the relevant additions are in `Source\Graphics\Renderer.*`, `Source\Graphics\SSSPass.*`, `Source\Graphics\SSSShared.h`, `Shaders\PBRPS.hlsl`, `Shaders\SSSSCS.hlsl`, and `CompositeCS.hlsl`. 

## Controls
Use W, A, S, D to move around, and the mouse to control the camera. Press Esc to quit.
