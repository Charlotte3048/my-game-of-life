# Game Of Life
## COMP0210 2024-25 Assignment 2


## Overview
This project implements Conway's Game of Life, a cellular automaton simulation, as part of the COMP0210 assignment. The project includes a library (`GolLib`) for the Game of Life logic, a command-line application (`Golsimulator`) to run simulations, and tests to verify the implementation. The `Golsimulator` application allows users to simulate the Game of Life using either a predefined grid from a file or a randomly generated grid, with options to specify the number of generations and save the final state to a file.

The project has been developed up to Part 2.4 of the assignment, which includes:
- Command-line interface (CLI) for running simulations.
- Support for loading grids from files (e.g., `test/data/glider.txt`).
- Support for generating random grids with a specified seed.
- Saving the final grid state to the `output/` directory.
- Documentation of test case results in `Responses.md`.

## Building and Running the Project

This section provides the commands and methods to build and run the project, including the `Golsimulator` application, as of the completion of Part 2.4.

### Prerequisites
- **Operating System**: Linux (e.g., Ubuntu in a VS Code Dev Container).
- **Tools Required**:
  - CMake (version 3.10 or higher)
  - A C++ compiler (e.g., `g++`)
  - `make` (for building the project)
- **Dependencies**: None (the project uses the C++ Standard Library).

Ensure you are working in the project root directory:
```bash
cd /workspaces/COMP0210Assignment2
```

### Step 1: Create the Output Directory
The `Golsimulator` application saves output files to the `output/` directory. Create this directory if it doesn’t already exist:
```bash
mkdir -p output
```

### Step 2: Build the Project
The project uses CMake to manage the build process. Follow these steps to build the project:

1. **Generate the Build System**:
   Create a `build/` directory and generate the build system using CMake:
   ```bash
   cmake -B build
   ```
   This command creates the build system in the `build/` directory, including Makefiles for compilation.

2. **Compile the Project**:
   Build the project using the generated build system:
   ```bash
   cmake --build build
   ```
   This compiles the `GolLib` library, the `Golsimulator` application, and the tests. The `Golsimulator` executable will be placed in `build/bin/`.

### Step 3: Run the Golsimulator Application
The `Golsimulator` application is a command-line tool that runs Game of Life simulations. It must be executed from the `build/bin/` directory because the file paths in the code are relative to this directory.

1. **Navigate to the Executable Directory**:
   ```bash
   cd build/bin
   ```

2. **View Available Options**:
   To see the available command-line options, use the `--help` flag:
   ```bash
   ./Golsimulator --help
   ```
   This will display:
   ```
   Usage: ./Golsimulator [options]
   Options:
     --help, -h                Display this help message and exit
     --file <file>, -f <file>  Load initial grid from a file (relative to project root, e.g., test/data/glider.txt)
     --random <rows> <cols> <alive_cells>, -r <rows> <cols> <alive_cells>
                               Initialize a random grid with specified dimensions and number of alive cells
     --seed <seed>, -s <seed>  Set the random seed (only with --random)
     --generations <n>, -g <n> Number of generations to simulate
     --output <file>, -o <file> Save the final grid to a file (will be saved in output/ directory)
   ```

3. **Run with a File Input (e.g., glider.txt)**:
   To run the simulation with the `glider.txt` input file for 26 generations and save the final state to `output/glider_26.txt`:
   ```bash
   ./Golsimulator --file test/data/glider.txt --generations 26 --output glider_26.txt
   ```
   - The application will print the initial state and each generation to the console.
   - The final state will be saved to `output/glider_26.txt`.

4. **Run with Random Initialization**:
   To run the simulation with a 7x7 grid, 15 randomly placed alive cells (using seed 42), for 4 generations, and save the final state to `output/random_7x7_4.txt`:
   ```bash
   ./Golsimulator --random 7 7 15 --seed 42 --generations 4 --output random_7x7_4.txt
   ```
   - The application will print the initial state and each generation to the console.
   - The final state will be saved to `output/random_7x7_4.txt`.

### Step 4: Verify Output Files
The output files are saved in the `output/` directory at the project root. To view the results:

1. **Navigate to the Project Root**:
   ```bash
   cd /workspaces/COMP0210Assignment2
   ```

2. **Check the Output Files**:
   - For the glider simulation:
     ```bash
     cat output/glider_26.txt
     ```
   - For the random grid simulation:
     ```bash
     cat output/random_7x7_4.txt
     ```



### Notes
- **File Paths**: The `--file` option expects paths relative to the project root (e.g., `test/data/glider.txt`). The application adjusts the path internally to work when run from `build/bin/`.
- **Output Directory**: Ensure the `output/` directory exists before running the application, or the application will fail to save the output file.
- **Rebuilding**: If you modify the source code, repeat the build steps (`cmake -B build` and `cmake --build build`) to recompile the project.

## Project Structure
The project is organized as follows:
- `app/`: Contains the `Golsimulator` application (`Golsimulator.cpp`) and another application (`GolStillLifeFinder.cpp`) for finding still life patterns (not yet implemented).
  - `CMakeLists.txt`: Build configuration for the applications.
- `GolLib/`: Contains the Game of Life library implementation.
  - `include/`: Header files (`GameOfLife.h`, `GolGrid.h`).
  - `source/`: Source files (`GameOfLife.cpp`, `GolGrid.cpp`).
  - `CMakeLists.txt`: Build configuration for the library.
- `test/`: Contains test cases and input files.
  - `data/`: Input files (e.g., `glider.txt`).
  - `GoLTests.cpp`: Test cases for the Game of Life implementation.
  - `CMakeLists.txt`: Build configuration for the tests.
- `build/`: Build directory containing compiled artifacts (e.g., `build/bin/Golsimulator`).
- `output/`: Directory for storing output files generated by the `Golsimulator` application (e.g., `glider_26.txt`, `random_7x7_4.txt`).
- `CMakeLists.txt`: Root CMake configuration file.
- `README.md`: This file, providing project documentation.
- `Responses.md`: Documentation of test case results (e.g., Part 2.4 outputs).

## Results
The results of running the `Golsimulator` application for the test cases in Part 2.4 are documented in `Responses.md`. This includes:
- The output of running the glider pattern for 26 generations.
- The output of running a 7x7 random grid with 15 alive cells (seed 42) for 4 generations.

