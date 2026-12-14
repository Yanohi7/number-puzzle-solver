# NumberPuzzleSolver · BaD-2026

A C++ program that finds the longest sequence of overlapping numeric fragments.

## Requirements

- A C++17-compatible compiler.
- No third-party libraries or IDE required.

The `source.txt` file contains [142 fragments from PortaOne](https://dl.portaone.com/pluginfile.php/87032/mod_assign/intro/source.txt).

## Build and Run

Open a terminal in the folder containing `puzzle.cpp` and `source.txt`.

### Windows (PowerShell or CMD)

Requires GCC (MinGW-w64) added to PATH.

```powershell
g++ -std=c++17 -O2 puzzle.cpp -o puzzle.exe
.\puzzle.exe source.txt result.txt
```

### Linux

Requires GCC (g++).

Install on Ubuntu/Debian if necessary:

```sh
sudo apt update && sudo apt install g++
```

Compile and run:

```sh
g++ -std=c++17 -O2 puzzle.cpp -o puzzle
./puzzle source.txt result.txt
```

### macOS

Requires Apple Clang.

Install Command Line Tools if necessary:

```sh
xcode-select --install
```

Compile and run:

```sh
clang++ -std=c++17 -O2 puzzle.cpp -o puzzle
./puzzle source.txt result.txt
```

## Result

The longest sequence is saved to `result.txt`.

- Input fragments: 142
- Used fragments: 67
- Sequence length: 270 digits

To process a different dataset, replace the contents of `source.txt` with numeric fragments, one per line.

Google Search and Gemini AI were used to help solve this task.
