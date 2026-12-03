# Word Counting Tool in C

## Quick Start

### Option 1: Download Pre-built Executable (Windows)
1. Go to the **[Releases](../../releases)** page.
2. Download the latest `.exe` file under **Assets**.
3. Run `word_counter.exe` from Command Prompt or double-click to launch.

### Option 2: Compile from Source
Requires `gcc` or `clang`.

```bash
gcc word-count-tool.c -o word_counter
```

**Run on Windows:**
```cmd
word_counter.exe
```

**Run on Linux / macOS:**
```bash
./word_counter
```

## Usage

1. **Count from Direct Text Input:** Type or paste your text, then press `Ctrl+Z` followed by `Enter` (Windows) or `Ctrl+D` (Linux/macOS) to finish.
2. **Count from a Text File (`.txt`):** Enter the filename or full path (e.g., `sample.txt`).
3. **Exit:** Close the program.

## Example Output

```text
--- Text Analysis Result ---
Total Words      : 12
Total Characters : 68 (including spaces)
Characters Only  : 57 (excluding spaces)
Total Lines      : 2
-----------------------------------------
```

## Project Structure

```text
├── word_counter.c      # Main C source code
├── screenshots/        # Application screenshots
├── .gitignore          # Ignores compiled binaries (*.exe, *.o)
└── README.md           # Project documentation
```

## License

This project is licensed under the MIT License.
