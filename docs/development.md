# Development

Configure and build with CMake presets:

```bash
cmake --preset default
cmake --build --preset default
ctest --preset default
```

Format the project with the repository `.clang-format` configuration.

The intended development environment is Linux or WSL with CMake, Ninja,
Clang/GCC tooling, and Docker available.
