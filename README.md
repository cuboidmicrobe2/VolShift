# VolShift

A [Geode](https://geode-sdk.org) mod for Geometry Dash that lets you change the music and SFX volume with your mouse wheel, without opening the settings menu.

## Controls

| Hold and scroll | Changes |
|---|---|
| `Alt` | Music volume |
| `Alt` + `Shift` | Music volume, 1% at a time |
| `Alt` + `Ctrl` | SFX volume |
| `Alt` + `Ctrl` + `Shift` | SFX volume, 1% at a time |

A small box in the bottom right corner shows both volumes while you scroll.

## Settings

| Setting | Default | Range |
|---|---|---|
| Volume Step: percent changed per scroll step | 5 | 1-25 |

## Building on Windows

You need:

- The [Geode SDK and CLI](https://docs.geode-sdk.org), with the `GEODE_SDK` environment variable set
- Visual Studio with the C++ workload
- CMake 3.21 or newer, and Ninja
- LLVM, only for the Clang preset

Run these from an x64 Native Tools Command Prompt:

```
cmake --preset x64-Clang
cmake --build --preset x64-Clang
```

The Clang preset expects LLVM in `E:/DevTools/LLVM`. Change the path in `CMakePresets.json` if yours is somewhere else, or use the `x64-MSVC` preset instead.

The built `.geode` file ends up in `out/build/<preset name>/`.
