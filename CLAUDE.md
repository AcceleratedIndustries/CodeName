# CLAUDE.md

This file provides guidance to Claude Code (claude.ai/code) when working with code in this repository.

## Project Overview

`codename` is a C program that generates memorable PascalCase project names by randomly combining adjectives and nouns. Names are tracked in a history file to ensure uniqueness.

## Build Commands

```bash
make              # Build the program
make clean        # Remove build artifacts
make install      # Install to /usr/local/bin
./codename        # Run with default (2 components)
./codename 3      # Run with 3 components
```

## Architecture

### Core Components

- **Word File Management**: Reads adjectives and nouns from `~/.config/CodeName/{adjectives.txt,nouns.txt}`
- **Name Generation**: Randomly selects words and combines them in PascalCase format
- **Collision Detection**: Checks `~/.config/CodeName/generated.txt` for duplicates (up to 100 retry attempts)
- **History Tracking**: Appends new codenames to `generated.txt`

### Generation Patterns

- 2 components: Adjective + Noun (e.g., "AgilePorpoise")
- 3 components: Adjective + Adjective + Noun (e.g., "CoolPorcelainAstrolabe")

### Key Requirements

- C99 or later
- Auto-create `~/.config/CodeName/` and resource files if missing
- RNG seeding: use `time(NULL) + getpid()` for better randomness
- Exit 0 on success, non-zero on failure
- Output codename to stdout only (for piping)
- Errors go to stderr

### Initial Word Lists

See `prompt.md` for the initial content of `adjectives.txt` (34 words) and `nouns.txt` (35 words).

## Error Handling Priorities

- File I/O failures (missing files, permission errors)
- Memory allocation failures
- Empty or malformed word files
- Collision retry exhaustion (after 100 attempts)
- Invalid command-line arguments
