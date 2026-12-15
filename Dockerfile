# Base image: Ubuntu 24.04
FROM ubuntu:24.04

# Avoid interactive questions during package install
ENV DEBIAN_FRONTEND=noninteractive

# Install C++ compiler, CMake, libpqxx (PostgreSQL C++ library) and pg_isready
RUN apt-get update && apt-get install -y --no-install-recommends \
        build-essential cmake pkg-config libpqxx-dev postgresql-client \
    && rm -rf /var/lib/apt/lists/*

# Work inside /app
WORKDIR /app

# Copy project files into the image
COPY CMakeLists.txt ./
COPY include ./include
COPY src ./src
COPY tests ./tests

# Build the application
RUN cmake -S . -B build && cmake --build build

# Run the CLI; arguments after the image name are passed to sis
ENTRYPOINT ["./build/sis"]
