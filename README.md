# mypreprocessor

A modular C preprocessor tool that processes a C source file and generates an expanded `.i` file.

## Features
- **Comment Removal**: Removes single-line (`//`) and multi-line (`/* ... */`) comments while preserving string/character literals and line structure[cite: 2].
- **File Inclusion**: Expands `#include <filename>` and `#include "filename"` directives recursively[cite: 2].
- **Macro Substitution**: Supports both object-like (`#define PI 3.14`) and function-like (`#define SQUARE(x) ((x)*(x))`) macros[cite: 2].
