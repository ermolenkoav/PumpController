# PumpController

PumpController is a Qt desktop application for operating a six-cartridge gas–air mixing and delivery unit over a serial (COM) port. It prepares gas–air mixtures of set concentrations, then delivers them on a timed schedule. Cartridges fire either in fixed order or in random order. Each delivery is logged to a CSV file.

## Features

- **Serial connection.** Pick an available port from a list. The link runs at 115200 baud, 8 data bits, no parity, 1 stop bit, with no flow control.
- **Mixture preparation.** Set up to six cartridges (A–F), each either by concentration (g/cm³) or directly by the number of mixing cycles ("Times to mix"). Cartridges left at 0 are skipped.
- **Working volume.** Set from 1 to 9, sent as tens of percent (10–90 %).
- **Timed delivery.**
  - **Sequence Start** fires the active cartridges in order, A → F, one per tick.
  - **Shuffle Start** fires them in a random order. Each pass is reshuffled.
  - Configurable number of deliveries, gas supply time (1–9 s) and delay between deliveries (1–100 s).
  - Pause, resume and stop controls.
- **Cleaning Air System.** Purges every cartridge.
- **Manual commands.** Send a raw command string to the device.
- **Persistent settings.** Concentrations, timings, working volume, COM port and window position are saved to `settings.json`.
- **Event log.** Each run writes delivery events with timestamps to `logs_YYYYMMDD_HHMMSS.csv`.

## How the mixing count is calculated

In concentration mode, the number of mixing cycles `n` for a cartridge is:

```
n = round( ln(C / Cf) / ln(Cf / V) )
```

| Symbol | Meaning |
|---|---|
| `C` | the cartridge concentration you enter |
| `Cf` | the target final concentration, `1e-15` |
| `V` | the working volume in percent |

Valid values of `n` are 0–20. A cartridge whose `n` falls outside that range is not sent.

## Device command protocol

Every command is ASCII text. It starts with the cartridge letter (`A`–`F`), followed by an opcode and its arguments:

| Command | Length | Meaning |
|---|---|---|
| `<c>6<v><nn>` | 5 | Prepare the mixture. `v` is the working volume digit; `nn` is the two-digit mixing count (`00`–`20`). |
| `<c>T<s>` | 3 | Set the gas supply time to `s` seconds (`1`–`9`). |
| `<c>S` | 2 | Start delivery from the cartridge. This is the command that gets logged. |
| `<c>L` | 2 | Close the valve. |
| `<c>A` | 2 | Purge the cartridge (cleaning). |
| `AP` | 2 | Stop delivery. |

## Requirements

- CMake 3.21 or newer, with Ninja recommended
- A C++17 compiler: MSVC, Clang or GCC
- [Qt 6.12 LTS](https://www.qt.io/) with the Core, Widgets and SerialPort modules
- [POCO](https://pocoproject.org/), Foundation and JSON components
- [GoogleTest](https://github.com/google/googletest), only needed for the unit tests

The easiest way to get the dependencies is [vcpkg](https://vcpkg.io/). Its manifest in `vcpkg.json` pins Qt to version 6.12 or newer.

## Building

### With vcpkg and the CMake preset

```sh
export VCPKG_ROOT=/path/to/vcpkg
cmake --preset ninja-multi-vcpkg
cmake --build --preset ninja-vcpkg-release
ctest --preset test-debug          # after building the Debug configuration
```

The build output goes to `builds/ninja-multi-vcpkg/`.

### With system packages

```sh
cmake -G Ninja -DCMAKE_BUILD_TYPE=Release -B build
cmake --build build
```

If Qt is not on the default search path, add `-DCMAKE_PREFIX_PATH=/path/to/Qt/6.12.1/<platform>`.

### Build options

| Option | Default | Description |
|---|---|---|
| `ENABLE_UNIT_TESTS` | `ON` for Debug and multi-config generators | Build the GoogleTest unit tests |
| `ENABLE_CPACK` | `ON` | Generate CPack packaging configuration |
| `USE_NSIS` | `ON` on Windows | Package with NSIS instead of ZIP |
| `WARNINGS_AS_ERRORS` | `OFF` | Treat compiler warnings as errors |
| `OPT_ASAN` | `OFF` | Build with AddressSanitizer |

### Packaging

```sh
cpack -C Release --config build/CPackConfig.cmake
```

The package includes the Qt runtime, which is deployed with `qt_generate_deploy_app_script`. On Windows the NSIS installer also creates a desktop shortcut.

### Build number

Every Release build increments a build counter. The starting value comes from `cmake/BuildNumberCache.txt`. The current number is written to the generated `buildNumber.h` and appears in `APP_VERSION_STR`. Generated headers stay in the build directory; nothing in the source tree is modified.

## Usage

1. Connect the device. Click **Search** and pick its COM port. The button changes to **Connected**.
2. Set the **Working Volume**. Choose **g/cm^3** or **Times to mix**, then fill in the values for the cartridges you want to use.
3. Click **Prepare a gas air mixture**.
4. Set **number of innings**, **Supply Time** and **Delay Time**. Choose **Sequence Start** or **Shuffle Start**.
5. Click **Start**. While a run is going, **Pause** suspends and resumes it, and **Stop** halts delivery.
6. When you close the window, choose whether to save the current session to `settings.json`.

## Project structure

```
apps/            Application entry point, icon and resources
businessLogic/   MVC core
  mainwindow.*     Qt Widgets UI (view)
  controller.*     Serial port handling and command dispatch
  model.*          Mixture calculation and command encoding
  settings.*       JSON workspace persistence (POCO)
  csvLog.*         CSV delivery log
cmake/           Build options, compiler flags, dependencies, packaging, build counter
tests/           GoogleTest unit tests
```

## License

[MIT](LICENSE) © 2024 Alexey Ermolenko
