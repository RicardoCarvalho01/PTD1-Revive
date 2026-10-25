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

> **Status:** Early development. Local SQLite-backed account registration and login are implemented. The endpoints are provisional development APIs, not yet confirmed to match the original Flash client protocol.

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
- OpenSSL (PBKDF2-HMAC-SHA-256 password hashing)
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

The development server binds to `127.0.0.1:8080` by default and creates `data/ptd1.db`.
Both settings can be overridden with command-line options or environment variables:

```bash
# Set the HTTP port
./build/default/ptd1-server --port 9090

# Set both the port and database path
./build/default/ptd1-server --port 9090 --db-path ./data/dev.db

# Or configure through the environment
PTD1_PORT=9090 PTD1_DB_PATH=./data/dev.db ./build/default/ptd1-server

# Print available options
./build/default/ptd1-server --help
```

Command-line options take precedence over environment variables. `PTD1_PORT` accepts
integers from `1` through `65535`; invalid values and unknown options cause startup to fail.

### Local account API (provisional)

These endpoints are for development and are **not yet claimed to be compatible** with the original Flash client's protocol.

Register with `POST /api/accounts/register`:

```json
{"username":"trainer","password":"choose-a-password"}
```

Log in with `POST /api/accounts/login` using the same JSON shape. Passwords are stored as salted PBKDF2-HMAC-SHA-256 hashes, not plaintext. Registration returns `201` on success; login returns `200` on success and `401` for invalid credentials. Invalid request bodies return `400`.

Account creation currently has no rate limiting, session issuance, or transport security. Keep this development service bound to localhost.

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
