# CodeName

A lightweight C program that generates memorable PascalCase project codenames with collision detection and history tracking.

## Features

- **Random Generation**: Combines adjectives and nouns into memorable PascalCase names
- **Collision Detection**: Automatically checks for duplicates and retries (up to 100 attempts)
- **History Tracking**: Maintains a record of all generated names
- **Configurable**: Supports 2 or 3 component names
- **Zero Dependencies**: Pure C99 with no external libraries

## Installation

### From Source

```bash
git clone https://github.com/AcceleratedIndustries/CodeName.git
cd CodeName
make
sudo make install
```

### Manual Build

```bash
gcc -Wall -Wextra -std=c99 -O2 -o codename codename.c
```

## Usage

### Basic Usage

```bash
# Generate a 2-component name (default)
codename
# Output: AgilePorpoise

# Explicitly specify 2 components
codename 2
# Output: GoldenFalcon

# Generate a 3-component name
codename 3
# Output: CrystalBoldPhoenix
```

### Shell Integration

```bash
# Capture output in a variable
PROJECT=$(codename)
echo "New project: $PROJECT"

# Use in scripts
mkdir "$(codename)"

# Create multiple directories
for i in {1..5}; do
    mkdir "$(codename 3)"
done
```

### Piping

```bash
# Convert to lowercase
codename | tr '[:upper:]' '[:lower:]'

# Use with other tools
codename | xargs -I {} git init {}
```

## Configuration

CodeName stores its configuration and data in `~/.config/CodeName/`:

- **adjectives.txt** - List of adjectives (one per line)
- **nouns.txt** - List of nouns (one per line)
- **generated.txt** - History of all generated names

These files are automatically created with default word lists on first run. You can customize them by editing the text files directly.

### Adding Custom Words

```bash
# Add new adjectives
echo "Cosmic" >> ~/.config/CodeName/adjectives.txt

# Add new nouns
echo "Nebula" >> ~/.config/CodeName/nouns.txt
```

## Name Generation

### 2-Component Names
Format: `Adjective + Noun`

Examples:
- AgilePorpoise
- BoldFalcon
- CrystalDragon

### 3-Component Names
Format: `Adjective + Adjective + Noun`

Examples:
- SilentGoldenPhoenix
- CrimsonAzureRaven
- QuantumElectricTiger

## Error Handling

The program exits with status 0 on success, non-zero on failure:

- **Invalid Arguments**: Components must be 2 or 3
- **File I/O Errors**: Cannot create/read configuration files
- **Empty Word Files**: Word lists must contain at least one entry
- **Collision Exhaustion**: Failed to generate unique name after 100 attempts
- **Memory Allocation**: System out of memory

All errors are reported to stderr.

## Build Targets

```bash
make           # Build the binary
make clean     # Remove build artifacts
make install   # Install to /usr/local/bin (requires sudo)
```

## Default Word Lists

The program ships with:
- **34 adjectives**: Agile, Bold, Crystal, Silent, Golden, Iron, Crimson, Azure, Jade, Quantum, Cosmic, Electric, Midnight, Dawn, Thunder, Velocity, Phantom, Shadow, Prism, Nebula, Cascade, Titan, Nova, Zenith, Radiant, Obsidian, Amber, Cobalt, Violet, Arctic, Tempest, Serenity, Apex, Vortex
- **35 nouns**: Falcon, Porpoise, Astrolabe, Phoenix, Dragon, Raven, Tiger, Pegasus, Griffin, Sphinx, Compass, Anchor, Horizon, Summit, Forge, Anvil, Catalyst, Prism, Beacon, Citadel, Fortress, Harbor, Odyssey, Quest, Venture, Arsenal, Atlas, Eclipse, Comet, Pulsar, Nebula, Galaxy, Matrix, Nexus, Vertex

## Technical Details

- **Language**: C99
- **Random Seed**: `time(NULL) + getpid()` for better uniqueness
- **Max Retries**: 100 attempts before failure
- **Max Word Length**: 256 characters
- **Max Words**: 1000 per file

## License

MIT License - See LICENSE file for details

## Contributing

Contributions welcome! Please submit issues and pull requests on GitHub.

## Author

Accelerated Industries
