# Templater

A lightweight command-line utility for managing and copying project templates.

Templater lets you maintain a collection of reusable project templates and quickly copy them into your current working directory.

## Features

- **List templates** – View available templates.
- **Copy templates** – Copy a template into the current working directory.
- **Configurable template directory** – Choose where your templates are stored.
- **Path validation** – Protects against invalid template names and directory traversal.
- **Error handling** – Uses C++23 `std::expected` for explicit error handling.

## Requirements

- C++23 compatible compiler.
- CMake 3.25 or newer.
- A standard library implementation supporting the C++23 features used by the project.

## Installation

### Build from source

Clone the repository:

```bash
git clone https://github.com/jpenno/templater.git
cd templater
```

Configure the project:

```bash
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
```

Build:

```bash
cmake --build build
```

The executable will be available at:

```text
build/templater
```

## Configuration

Templater uses a configuration file named `templater.conf` to determine where your templates are stored.

It searches for the configuration file in the following order:

1. `./templater.conf`
2. `~/.config/templater/templater.conf`
3. `~/.config/templater.conf`
4. `~/template.conf`
5. `~/.templater.conf`

The first configuration file found is used.

### Configuration format

The configuration file uses a simple `key: value` format.

```yaml
template_dir_path: ~/Documents/templates/
```

`template_dir_path` specifies the directory containing your templates.

The `~` prefix is expanded using the `HOME` environment variable.

### Example directory structure

```text
Documents/
└── templates/
    ├── cpp-project/
    │   ├── CMakeLists.txt
    │   ├── src/
    │   │   └── main.cpp
    │   └── include/
    ├── python-project/
    │   ├── main.py
    │   └── requirements.txt
    └── rust-project/
        ├── Cargo.toml
        └── src/
            └── main.rs
```

Each directory inside the configured template directory represents an available template.

## Usage

Templater provides two commands.

### List templates

Display all available templates:

```bash
templater list
```

Example output:

```text
Templates
  cpp-project
  python-project
  rust-project
```

### Copy a template

Copy a template into your current working directory:

```bash
templater copy cpp-project
```

Run this command from the directory where you want the template copied.

For example:

```bash
mkdir my-new-project
cd my-new-project

templater copy cpp-project
```

The template directory is copied recursively.

## Development

Templater uses CMake as its build system and targets C++23.

The project enables the following compiler warnings:

- `-Wall`
- `-Wextra`
- `-Wconversion`
- `-Wshadow`
- `-Wpedantic`
- `-Werror`

To build a debug version:

```bash
cmake -S . -B build -DCMAKE_BUILD_TYPE=Debug
cmake --build build
```

To build a release version:

```bash
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build
```

## License

No license has been specified yet.
