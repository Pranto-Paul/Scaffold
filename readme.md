# Scaffold

A modular, menu-driven management system built in C. Scaffold enables administrators to create custom applications, define specific data fields, and manage records through a CRUD (Create, Read, Update, Delete) interface.

## Features

- **Custom Application Scaffolding**: Define application structures with multiple management modules.
- **Dynamic Field Definitions**: Support for custom data fields per management module.
- **Record Management**: In-memory storage and management of records.
- **Role-based Menus**: Admins create and list management types; users manage their records.
- **Binary Persistence**: Saves and loads application data in `data/scaffold.dat` on macOS and Windows.
- **C11 Build System**: Professional build configuration using GCC and Make.

## Project Structure

```text
.
├── Makefile          # Build configuration
├── bin/              # Compiled executables (git-ignored)
├── data/             # Runtime binary save (created automatically, git-ignored)
│   └── scaffold.dat
├── include/          # Header files
│   ├── app.h         # Application initialization
│   ├── management.h  # Management operations
│   ├── menu.h        # Interactive menu entry point
│   ├── models.h      # Core data structures
│   ├── record.h      # Record operations
│   └── storage.h     # Binary persistence
├── src/              # Source files
│   ├── app.c         # Application initialization
│   ├── main.c        # Initializes and starts the application
│   ├── management.c  # Management operations
│   ├── menu.c        # Main and record menus
│   ├── record.c      # Record CRUD operations
│   └── storage.c     # Binary persistence
└── readme.md         # Project documentation
```

## Data Model

The system uses a hierarchical data model to manage applications, modules, and records.

```mermaid
classDiagram
    class Application {
        int management_count
        int next_management_id
        int next_record_id
        Management management[MAX_MANAGEMENTS]
    }
    class Management {
        int id
        char name[MAX_NAME_LENGTH]
        int field_count
        char fields[MAX_FIELDS][MAX_NAME_LENGTH]
        int record_count
        Record records[MAX_RECORDS]
    }
    class Record {
        int id
        char values[MAX_FIELDS][MAX_VALUE_LENGTH]
    }
    Application "1" o-- "0..MAX_MANAGEMENTS" Management
    Management "1" o-- "0..MAX_RECORDS" Record
```

## Build and Run

### Prerequisites

- GCC compiler
- Make build tool
- On Windows, use MinGW-w64 GCC with GNU Make (for example, through MSYS2).

### Instructions

1. **Build the project**:
   ```bash
   make
   ```

2. **Run the application**:
   ```bash
   ./bin/scaffold
   ```
   Choose **Admin** to create management types (password: `admin`), or choose
   **User** to browse management types and manage their records.
   On Windows, run `bin/scaffold.exe`.

3. **Clean build artifacts**:
   ```bash
   make clean
   ```

Application data is stored as a raw binary copy of the `Application` structure.
The save file is tied to the current structure layout and compiler/platform ABI;
changes to the data structures may require a migration or a fresh save file.
Use separate save files when switching between macOS and Windows; raw structure
files are not guaranteed to be compatible across platforms or compilers.

## Status

The project is currently in the initial scaffolding phase. The build system and core data models are implemented, and the application entry point is established.

---
🤖 Generated with [Claude Code](https://claude.com/claude-code)
