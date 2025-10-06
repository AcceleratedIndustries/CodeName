Create a C program called codename that generates memorable project codenames. Requirements:
Program Behavior:

Accept a command-line argument (2 or 3) to specify the number of name components; default to 2 if not specified
Generate a PascalCase codename by randomly selecting words from text files
Check if the generated codename already exists in the history file; if it does, generate a new one (up to 100 retry attempts)
Append the new codename to the history file
Output the codename to stdout (for piping to other tools)
Exit with status 0 on success, non-zero on failure

File Structure:
All files should be in ~/.config/CodeName/:

adjectives.txt - one adjective per line
nouns.txt - one noun per line
generated.txt - history of all generated codenames, one per line

Generation Logic:

For 2-component names: Adjective + Noun (e.g., "AgilePorpoise")
For 3-component names: Adjective + Adjective + Noun (e.g., "CoolPorcelainAstrolabe")
If a generated name exists in generated.txt, regenerate (up to 100 attempts)
If all attempts fail, report error to stderr and exit with non-zero status

Technical Requirements:

Pure C (C99 or later)
Create ~/.config/CodeName/ directory if it doesn't exist
Create resource files with the content below if they don't exist
Proper error handling (file I/O, malloc failures, missing files, etc.)
Seed random number generator appropriately (use time + process ID)
Clean memory management (no leaks)
Handle edge cases (empty files, very long words, etc.)

Initial Content for adjectives.txt:
Agile
Bold
Crystal
Silent
Golden
Iron
Crimson
Azure
Jade
Quantum
Cosmic
Electric
Midnight
Dawn
Thunder
Velocity
Phantom
Shadow
Prism
Nebula
Cascade
Titan
Nova
Zenith
Radiant
Obsidian
Amber
Cobalt
Violet
Arctic
Tempest
Serenity
Apex
Vortex

Initial Content for nouns.txt:
Falcon
Porpoise
Astrolabe
Phoenix
Dragon
Raven
Tiger
Pegasus
Griffin
Sphinx
Compass
Anchor
Horizon
Summit
Forge
Anvil
Catalyst
Prism
Beacon
Citadel
Fortress
Harbor
Odyssey
Quest
Venture
Arsenal
Atlas
Eclipse
Comet
Pulsar
Nebula
Galaxy
Matrix
Nexus
Vertex

Build:

Provide a simple Makefile with all, clean, and install targets
Binary name: codename
Install target should copy binary to /usr/local/bin (or suggest this)

Usage Examples:
codename          # Generates 2-component name
codename 2        # Generates 2-component name
codename 3        # Generates 3-component name
PROJECT=$(codename)  # Capture in variable


