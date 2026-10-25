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


## Local account storage

The server creates its SQLite database at `data/ptd1.db` by default. Set
`PTD1_DB_PATH` to change the path. Docker Compose stores the database in the
persistent `ptd1-data` named volume. The SQLite repository is tested separately
from the account service so persistence behavior does not depend on the HTTP
server being started.
