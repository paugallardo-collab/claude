# Snake

Snake clasico en modo consola/texto, escrito en C++17. Corre igual en Windows,
macOS y Linux: toda la diferencia entre plataformas queda aislada en
`src/platform.h` / `src/platform.cpp`; el resto del juego es C++ estandar puro.

## Controles

- Flechas o WASD para moverse.
- `q` para salir.

## Compilar en Windows

Requiere CMake y un compilador C++ (MinGW-w64 via MSYS2, o MSVC).

Con MinGW-w64 (MSYS2, toolchain UCRT64):

```
cmake -S . -B build -G "MinGW Makefiles"
cmake --build build
.\build\snake.exe
```

Con Visual Studio (MSVC):

```
cmake -S . -B build -G "Visual Studio 17 2022"
cmake --build build --config Release
.\build\Release\snake.exe
```

## Compilar en macOS / Linux

Requiere CMake y un compilador (Clang en macOS, GCC/Clang en Linux).

```
cmake -S . -B build
cmake --build build
./build/snake
```

## CI

`.github/workflows/build.yml` compila el proyecto en `windows-latest`,
`macos-latest` y `ubuntu-latest` en cada push, para verificar la portabilidad
real sin necesitar tener las tres plataformas a mano.
