# rayx

A physically based ray tracer written in modern C++.

This project began as an implementation of *Ray Tracing in One Weekend* and has since been extended with additional features and experiments in rendering.

## Prerequisites

* CMake (3.20 or later recommended)
* A C++17 compatible compiler
* Ninja (optional, for Ninja builds)
* GNU Make (optional, for Makefile builds)

## Clone

```bash
git clone https://github.com/pawanmna/rayx.git
cd rayx
```

## Build

### Ninja

```bash
mkdir build
cd build

cmake -G Ninja ..
ninja
```

### Make

```bash
mkdir build
cd build

cmake ..
make -j$(nproc)
```

> On macOS, replace `$(nproc)` with `$(sysctl -n hw.ncpu)` if desired.

## Run

### Linux

```bash
./build/raytracer > image.ppm
```

### Windows (PowerShell)

```powershell
.\build\raytracer.exe | Out-File -Encoding ascii image.ppm
```

## Output

The renderer writes the generated image in the PPM format. You can view the resulting `image.ppm` with any image viewer that supports the PPM format or convert it to PNG using tools such as ImageMagick.

<p align="center">
  <img src="images/image.png" width="1920" alt="rayx showcase">
</p>
