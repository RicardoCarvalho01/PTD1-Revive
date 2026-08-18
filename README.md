# PTD1 Revive

A local C++20 compatibility server for the **Pokémon Tower Defense 1** Flash client.

PTD1 Revive is an independent reimplementation of the server-side behavior
required by the original game client. It is designed to run completely locally,
without external services or accounts.

The project is based in part on the server and reverse-engineering work of
**JordanPlayz158**, particularly:

- [PTD1-Server-PHP](https://github.com/JordanPlayz158/PTD1-Server-PHP)
- [PTD1-Server-Docker](https://github.com/JordanPlayz158/PTD1-Server-Docker)

Those projects are behavioral references for the original client/server protocol.
PTD1 Revive is a separate C++ implementation and does not depend on the PHP
server.

> **Status:** Early development. The account service is implemented; protocol
> coverage is still being reverse-engineered.

## Goals

- Run the original client against a completely local server.
- Reproduce the HTTP behavior expected by the client.
- Provide local account functionality.
- Keep protocol, application logic, and persistence separated.
- Keep the implementation small and testable.
- Avoid unnecessary external infrastructure.

## Technology

- C++20
- Crow HTTP server
- Asio
- SQLite
- CMake + Ninja
- GoogleTest
- Docker
- GitHub Actions

## Architecture

```text
                 Original Flash Client
                         |
                         | HTTP
                         v
                +-------------------+
                |   Crow HTTP API   |
                |      Routes       |
                +---------+---------+
                          |
                          v
                +-------------------+
                |  Application      |
                |    Services       |
                +---------+---------+
                          |
                          v
                +-------------------+
                |   Repositories    |
                +---------+---------+
                          |
                          v
                +-------------------+
                |      SQLite       |
                +-------------------+
```

See [docs/architecture.md](docs/architecture.md) for the design notes.

## Quick Start

### Requirements

Ubuntu/WSL:

```bash
sudo apt update
sudo apt install -y build-essential cmake ninja-build clang-format clang-tidy
```

### Configure

```bash
cmake --preset default
```

### Build

```bash
cmake --build --preset default
```

### Test

```bash
ctest --preset default
```

### Run

```bash
./build/default/ptd1-server
```

The development server uses `127.0.0.1:8080`.

## Development

See [docs/development.md](docs/development.md).

Format source files with:

```bash
find inc src tests -type f \\
    \( -name '*.cpp' -o -name '*.hpp' -o -name '*.h' \) \\
    -print0 | xargs -0 clang-format -i
```

## Protocol and Flash Client

The protocol is being reverse-engineered incrementally. Confirmed behavior,
implemented behavior, and unknown behavior are kept distinct.

- [Protocol specification](docs/protocol.md)
- [Flash client setup](docs/flash-client.md)

## Repository Layout

```text
.
├── .github/workflows/    CI
├── docs/                 Documentation
├── inc/                  Public C++ headers
├── src/                  Production implementation
├── tests/                Tests
├── .clang-format         Formatting configuration
├── CMakeLists.txt        Build configuration
├── CMakePresets.json     CMake presets
├── Dockerfile            Container build
└── README.md             Project documentation
```

## Credits

PTD1 Revive builds on existing reverse-engineering and server implementation
work around Pokémon Tower Defense.

Special thanks to **JordanPlayz158** for the original server implementations and
reference work:

- [PTD1-Server-PHP](https://github.com/JordanPlayz158/PTD1-Server-PHP)
- [PTD1-Server-Docker](https://github.com/JordanPlayz158/PTD1-Server-Docker)

PTD1 Revive is an independent implementation and is not affiliated with,
endorsed by, or an official project of the original Pokémon Tower Defense
developers.

## License

See [LICENSE](LICENSE).
