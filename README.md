# NumberPuzzleSolver · BaD-2026

Requires a C++17 compiler. Open a terminal in the folder containing `puzzle.cpp`. The `source.txt` file contains [142 fragments from PortaOne](https://dl.portaone.com/pluginfile.php/87032/mod_assign/intro/source.txt).

**Windows · Developer Command Prompt for Visual Studio**

```bat
cl /std:c++17 /O2 /EHsc puzzle.cpp
puzzle.exe source.txt check.txt
```

**Linux · GCC**

```sh
g++ -std=c++17 -O2 puzzle.cpp -o puzzle
./puzzle source.txt check.txt
```

**macOS · Apple Clang**

```sh
clang++ -std=c++17 -O2 puzzle.cpp -o puzzle
./puzzle source.txt check.txt
```

Compare `check.txt` with the final answer in `result.txt` (270 digits).

Google Search and Gemini AI were used to help solve this task.
