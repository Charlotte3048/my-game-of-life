#include <omp.h>
#include "GameOfLife.h"
#include <iostream>
#include <string>

int main(int argc, char **argv) {
    // Variables to store command-line arguments
    std::string inputFile;
    std::string outputFile;
    size_t rows = 0, cols = 0, numAliveCells = 0;
    unsigned int seed = 0;
    int generations = 0;
    bool useFile = false, useRandom = false, useSeed = false, saveOutput = false;

    // Parse command-line arguments
    for (int i = 1; i < argc; ++i) {
        std::string arg = argv[i];

        if (arg == "--help" || arg == "-h") {
            // Display help message and exit
            std::cout << "Usage: " << argv[0] << " [options]\n"
                      << "Options:\n"
                      << "  --help, -h                Display this help message and exit\n"
                      << "  --file <file>, -f <file>  Load initial grid from a file\n"
                      << "  --random <rows> <cols> <alive_cells>, -r <rows> <cols> <alive_cells>\n"
                      << "                            Initialize a random grid with specified dimensions and number of alive cells\n"
                      << "  --seed <seed>, -s <seed>  Set the random seed (only with --random)\n"
                      << "  --generations <n>, -g <n> Number of generations to simulate\n"
                      << "Note: --file and --random are mutually exclusive.\n";
            return 0;
        }
        else if (arg == "--file" || arg == "-f") {
            if (i + 1 >= argc) {
                std::cerr << "Error: --file/-f requires a filename\n";
                return 1;
            }
            inputFile = "../../" + std::string(argv[++i]);
            useFile = true;
        }
        else if (arg == "--random" || arg == "-r") {
            if (i + 3 >= argc) {
                std::cerr << "Error: --random/-r requires rows, cols, and number of alive cells\n";
                return 1;
            }
            rows = std::stoul(argv[++i]);
            cols = std::stoul(argv[++i]);
            numAliveCells = std::stoul(argv[++i]);
            useRandom = true;
        }
        else if (arg == "--seed" || arg == "-s") {
            if (i + 1 >= argc) {
                std::cerr << "Error: --seed/-s requires a seed value\n";
                return 1;
            }
            seed = std::stoul(argv[++i]);
            useSeed = true;
        }
        else if (arg == "--generations" || arg == "-g") {
            if (i + 1 >= argc) {
                std::cerr << "Error: --generations/-g requires a number\n";
                return 1;
            }
            generations = std::stoi(argv[++i]);
            if (generations < 0) {
                std::cerr << "Error: Number of generations must be non-negative\n";
                return 1;
            }
        }
        else if (arg == "--output" || arg == "-o") {
          if (i + 1 >= argc) {
              std::cerr << "Error: --output/-o requires a filename\n";
              return 1;
          }
          outputFile = argv[++i];
          saveOutput = true;
      }
        else {
            std::cerr << "Error: Unknown argument '" << arg << "'. Use --help or -h for usage.\n";
            return 1;
        }
    }

    // Validate arguments
    if (useFile && useRandom) {
        std::cerr << "Error: --file and --random are mutually exclusive\n";
        return 1;
    }
    if (!useFile && !useRandom) {
        std::cerr << "Error: Must specify either --file or --random\n";
        return 1;
    }
    if (useSeed && !useRandom) {
        std::cerr << "Error: --seed can only be used with --random\n";
        return 1;
    }
    if (generations == 0 && generations != -1) { // Assuming generations == -1 means it wasn't set
        std::cerr << "Error: Must specify the number of generations with --generations or -g\n";
        return 1;
    }

    // Initialize the Game of Life
    gol::GameOfLife game([&]() -> gol::Grid {
        if (useFile) {
            return gol::Grid(inputFile);
        }
        else { // useRandom is true
            if (useSeed) {
                return gol::Grid(rows, cols, numAliveCells, seed);
            }
            else {
                return gol::Grid(rows, cols, numAliveCells);
            }
        }
    }());

    // Print the initial state
    std::cout << "Initial state:\n";
    game.printGrid();

    // Simulate the specified number of generations
    for (int i = 0; i < generations; ++i) {
        game.takeStep();
        std::cout << "Generation " << (i + 1) << ":\n";
        game.printGrid();
    }

    // Save the final state to the output file if specified
    if (saveOutput) {
      // Prepend the output/ directory path 
      std::string outputPath = "../../output/" + outputFile;
      std::ofstream outFile(outputPath);
      if (!outFile.is_open()) {
          std::cerr << "Error: Unable to open output file: " << outputPath << "\n";
          return 1;
      }

      const gol::Grid& finalGrid = game.getGrid();
      for (size_t row = 0; row < finalGrid.getRows(); ++row) {
          for (size_t col = 0; col < finalGrid.getCols(); ++col) {
              outFile << (finalGrid.getCell(row, col) ? 'o' : '-');
              if (col != cols - 1) outFile << ' ';
          }
          outFile << '\n';
      }
      outFile.close();
      std::cout << "Final state saved to " << outputPath << "\n";
  }

  return 0;
}
