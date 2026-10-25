FROM ubuntu:24.04 AS build

RUN apt-get update && apt-get install -y \\
    build-essential \\
    cmake \\
    ninja-build \\
    git \\
    && rm -rf /var/lib/apt/lists/*

WORKDIR /src
COPY . .

RUN cmake --preset default
RUN cmake --build --preset default

FROM ubuntu:24.04

RUN apt-get update && apt-get install -y --no-install-recommends libsqlite3-0 libssl3t64 && rm -rf /var/lib/apt/lists/*

WORKDIR /app
COPY --from=build /src/build/default/ptd1-server /app/ptd1-server

EXPOSE 8080

ENTRYPOINT ["/app/ptd1-server"]
