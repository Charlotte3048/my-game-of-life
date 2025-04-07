#include "GameOfLife.h"
#include "GolGrid.h"
#include <mpi.h>
#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <cstdlib>
#include <filesystem>

int main(int argc, char** argv) {
    // Initialize MPI
    MPI_Init(&argc, &argv);

    // Get the rank and size (number of processes)
    int rank, size;
    MPI_Comm_rank(MPI_COMM_WORLD, &rank);
    MPI_Comm_size(MPI_COMM_WORLD, &size);

    // Command-line arguments
    std::string inputFile;
    std::string outputFile;
    bool useFile = false;
    bool useRandom = false;
    size_t rows = 0, cols = 0, numAliveCells = 0;
    unsigned int seed = 0;
    int generations = 0;

    // Parse command-line arguments (only rank 0 parses and broadcasts)
    if (rank == 0) {
        for (int i = 1; i < argc; ++i) {
            std::string arg = argv[i];
            if (arg == "--help" || arg == "-h") {
                std::cout << "Usage: mpirun -np <num_procs> ./GolSimulatorMPI [options]\n"
                          << "Options:\n"
                          << "  --help, -h                Display this help message and exit\n"
                          << "  --file <file>, -f <file>  Load initial grid from a file (relative to project root, e.g., test/data/glider.txt)\n"
                          << "  --random <rows> <cols> <alive_cells>, -r <rows> <cols> <alive_cells>\n"
                          << "                            Initialize a random grid with specified dimensions and number of alive cells\n"
                          << "  --seed <seed>, -s <seed>  Set the random seed (only with --random)\n"
                          << "  --generations <n>, -g <n> Number of generations to simulate\n"
                          << "  --output <file>, -o <file> Save the final grid to a file (will be saved in output/ directory)\n";
                MPI_Finalize();
                return 0;
            }
            else if (arg == "--file" || arg == "-f") {
                if (i + 1 >= argc) {
                    std::cerr << "Error: --file/-f requires a filename\n";
                    MPI_Finalize();
                    return 1;
                }
                inputFile = "../../" + std::string(argv[++i]); // Adjust path for build/bin/

                useFile = true;
            }
            else if (arg == "--random" || arg == "-r") {
                if (i + 3 >= argc) {
                    std::cerr << "Error: --random/-r requires three arguments: <rows> <cols> <alive_cells>\n";
                    MPI_Finalize();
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
                    MPI_Finalize();
                    return 1;
                }
                seed = std::stoul(argv[++i]);
            }
            else if (arg == "--generations" || arg == "-g") {
                if (i + 1 >= argc) {
                    std::cerr << "Error: --generations/-g requires a number\n";
                    MPI_Finalize();
                    return 1;
                }
                generations = std::stoi(argv[++i]);
            }
            else if (arg == "--output" || arg == "-o") {
                if (i + 1 >= argc) {
                    std::cerr << "Error: --output/-o requires a filename\n";
                    MPI_Finalize();
                    return 1;
                }
                outputFile = "../../output/" + std::string(argv[++i]); // Adjust path for build/bin/
            }
            else {
                std::cerr << "Unknown option: " << arg << "\n";
                MPI_Finalize();
                return 1;
            }
        }

        // Validate arguments
        if (!useFile && !useRandom) {
            std::cerr << "Error: Must specify either --file or --random\n";
            MPI_Finalize();
            return 1;
        }
        if (useFile && useRandom) {
            std::cerr << "Error: Cannot specify both --file and --random\n";
            MPI_Finalize();
            return 1;
        }
        if (generations <= 0) {
            std::cerr << "Error: Number of generations must be positive\n";
            MPI_Finalize();
            return 1;
        }
        if (outputFile.empty()) {
            std::cerr << "Error: Must specify an output file with --output\n";
            MPI_Finalize();
            return 1;
        }
    }

    // Broadcast arguments to all processes
    MPI_Bcast(&useFile, 1, MPI_C_BOOL, 0, MPI_COMM_WORLD);
    MPI_Bcast(&useRandom, 1, MPI_C_BOOL, 0, MPI_COMM_WORLD);
    MPI_Bcast(&rows, 1, MPI_UNSIGNED_LONG, 0, MPI_COMM_WORLD);
    MPI_Bcast(&cols, 1, MPI_UNSIGNED_LONG, 0, MPI_COMM_WORLD);
    MPI_Bcast(&numAliveCells, 1, MPI_UNSIGNED_LONG, 0, MPI_COMM_WORLD);
    MPI_Bcast(&seed, 1, MPI_UNSIGNED, 0, MPI_COMM_WORLD);
    MPI_Bcast(&generations, 1, MPI_INT, 0, MPI_COMM_WORLD);

    // Broadcast inputFile and outputFile strings
    int inputFileLen = inputFile.size();
    MPI_Bcast(&inputFileLen, 1, MPI_INT, 0, MPI_COMM_WORLD);
    if (rank != 0) inputFile.resize(inputFileLen);
    MPI_Bcast(const_cast<char*>(inputFile.data()), inputFileLen, MPI_CHAR, 0, MPI_COMM_WORLD);

    int outputFileLen = outputFile.size();
    MPI_Bcast(&outputFileLen, 1, MPI_INT, 0, MPI_COMM_WORLD);
    if (rank != 0) outputFile.resize(outputFileLen);
    MPI_Bcast(const_cast<char*>(outputFile.data()), outputFileLen, MPI_CHAR, 0, MPI_COMM_WORLD);

    // Initialize the full grid on rank 0
    gol::Grid fullGrid(1, 1); // Temporary initialization
    if (rank == 0) {
        if (useFile) {
            fullGrid = gol::Grid(inputFile);
        } else {
            fullGrid = gol::Grid(rows, cols, numAliveCells, seed);
        }
        rows = fullGrid.getRows();
        cols = fullGrid.getCols();
    }

    // Broadcast grid dimensions to all processes
    MPI_Bcast(&rows, 1, MPI_UNSIGNED_LONG, 0, MPI_COMM_WORLD);
    MPI_Bcast(&cols, 1, MPI_UNSIGNED_LONG, 0, MPI_COMM_WORLD);

    // 1D Row-wise division: Calculate subgrid dimensions for this rank
    size_t rowsPerProcess = rows / size;
    size_t remainder = rows % size;
    size_t localRows = (rank < remainder) ? rowsPerProcess + 1 : rowsPerProcess;
    size_t startRow = (rank < remainder) ? rank * (rowsPerProcess + 1) : (remainder * (rowsPerProcess + 1) + (rank - remainder) * rowsPerProcess);

    // Test the dimensions of the sub-grid
    if (rank == 0) {
        std::cout << "Testing sub-grid dimensions:\n";
        std::cout << "Total rows: " << rows << ", Total cols: " << cols << ", Number of processes: " << size << "\n";
        std::cout << "Expected rows per process: " << rowsPerProcess << ", Remainder: " << remainder << "\n";
    }
    MPI_Barrier(MPI_COMM_WORLD); // Synchronize processes for clean output
    for (int r = 0; r < size; ++r) {
        if (rank == r) {
            std::cout << "Rank " << rank << ": localRows = " << localRows << ", cols = " << cols << ", startRow = " << startRow << "\n";
        }
        MPI_Barrier(MPI_COMM_WORLD); // Ensure output is ordered by rank
    }

    // Verify total rows
    size_t totalLocalRows = 0;
    MPI_Reduce(&localRows, &totalLocalRows, 1, MPI_UNSIGNED_LONG, MPI_SUM, 0, MPI_COMM_WORLD);
    if (rank == 0) {
        if (totalLocalRows == rows) {
            std::cout << "Dimension test passed: Total local rows (" << totalLocalRows << ") matches total rows (" << rows << ")\n";
        } else {
            std::cerr << "Dimension test failed: Total local rows (" << totalLocalRows << ") does not match total rows (" << rows << ")\n";
            MPI_Finalize();
            return 1;
        }
    }
    MPI_Barrier(MPI_COMM_WORLD);

    // Create local subgrid
    gol::Grid localGrid(localRows, cols);
    std::vector<char> fullGridData(rows * cols);
    std::vector<char> localGridData(localRows * cols);

    // Scatter the grid data
    if (rank == 0) {
        // Flatten the full grid into a 1D array
        for (size_t r = 0; r < rows; ++r) {
            for (size_t c = 0; c < cols; ++c) {
                fullGridData[r * cols + c] = fullGrid.getCell(r, c) ? 1 : 0;
            }
        }
    }

    // Calculate displacements and counts for MPI_Scatterv
    std::vector<int> sendcounts(size), displs(size);
    for (int i = 0; i < size; ++i) {
        size_t procRows = (i < remainder) ? rowsPerProcess + 1 : rowsPerProcess;
        sendcounts[i] = procRows * cols;
        displs[i] = (i < remainder) ? (i * (rowsPerProcess + 1) * cols) : ((remainder * (rowsPerProcess + 1) + (i - remainder) * rowsPerProcess) * cols);
    }

    MPI_Scatterv(fullGridData.data(), sendcounts.data(), displs.data(), MPI_CHAR,
                 localGridData.data(), localRows * cols, MPI_CHAR, 0, MPI_COMM_WORLD);

    // Populate the local grid
    for (size_t r = 0; r < localRows; ++r) {
        for (size_t c = 0; c < cols; ++c) {
            localGrid.setCell(r, c, localGridData[r * cols + c] != 0);
        }
    }

    // Test the correctness of the sub-grid
    if (rank == 0) {
        std::cout << "Testing sub-grid correctness:\n";
    }
    MPI_Barrier(MPI_COMM_WORLD);

    // For each process, compare its local grid with the corresponding section of the full grid
    std::vector<char> expectedLocalGridData(localRows * cols);
    if (rank == 0) {
        // Rank 0 prepares the expected data for each process and sends it
        for (int r = 0; r < size; ++r) {
            size_t procRows = (r < remainder) ? rowsPerProcess + 1 : rowsPerProcess;
            size_t procStartRow = (r < remainder) ? r * (rowsPerProcess + 1) : (remainder * (rowsPerProcess + 1) + (r - remainder) * rowsPerProcess);
            std::vector<char> procData(procRows * cols);
            for (size_t lr = 0; lr < procRows; ++lr) {
                for (size_t c = 0; c < cols; ++c) {
                    procData[lr * cols + c] = fullGrid.getCell(procStartRow + lr, c) ? 1 : 0;
                }
            }
            if (r == 0) {
                expectedLocalGridData = procData;
            } else {
                MPI_Send(procData.data(), procRows * cols, MPI_CHAR, r, 0, MPI_COMM_WORLD);
            }
        }
    } else {
        // Other ranks receive the expected data
        MPI_Recv(expectedLocalGridData.data(), localRows * cols, MPI_CHAR, 0, 0, MPI_COMM_WORLD, MPI_STATUS_IGNORE);
    }

    // Compare the local grid with the expected data
    bool subGridCorrect = true;
    for (size_t r = 0; r < localRows; ++r) {
        for (size_t c = 0; c < cols; ++c) {
            bool expected = expectedLocalGridData[r * cols + c] != 0;
            bool actual = localGrid.getCell(r, c);
            if (expected != actual) {
                subGridCorrect = false;
                std::cout << "Rank " << rank << ": Mismatch at local row " << r << ", col " << c
                        << ": expected " << (expected ? "alive" : "dead") << ", got " << (actual ? "alive" : "dead") << "\n";
            }
        }
    }

    // Gather the results of the test
    int localResult = subGridCorrect ? 1 : 0;
    int globalResult;
    MPI_Reduce(&localResult, &globalResult, 1, MPI_INT, MPI_MIN, 0, MPI_COMM_WORLD);

    if (rank == 0) {
        if (globalResult == 1) {
            std::cout << "Sub-grid correctness test passed: All sub-grids match the full grid.\n";
        } else {
            std::cerr << "Sub-grid correctness test failed: Some sub-grids do not match the full grid.\n";
            MPI_Finalize();
            return 1;
        }
    }
    MPI_Barrier(MPI_COMM_WORLD);

    // Create GameOfLife instance with the local subgrid
    gol::GameOfLife game(std::move(localGrid));

    // Print initial state (only rank 0 prints, gathers full grid)
    if (rank == 0) {
        std::cout << "\nInitial state:\n";
        fullGrid.printGrid();
    }
    MPI_Barrier(MPI_COMM_WORLD);

    // Allocate buffers for boundary rows
    std::vector<char> topGhostRow(cols), bottomGhostRow(cols);
    std::vector<char> sendTopRow(cols), sendBottomRow(cols);


    // Main simulation loop
    for (int g = 0; g < generations; ++g) {
        // Extract boundary rows to send
        if (localRows > 0) {
            for (size_t c = 0; c < cols; ++c) {
                sendTopRow[c] = game.getGrid().getCell(0, c) ? 1 : 0;
                if (localRows > 1) {
                    sendBottomRow[c] = game.getGrid().getCell(localRows - 1, c) ? 1 : 0;
                } else {
                    sendBottomRow[c] = sendTopRow[c];
                }
            }
        }

        // Exchange boundary rows
        MPI_Request req[4];
        int reqCount = 0;

        // Send top row to previous process and receive top ghost row from next process
        if (rank > 0) {
            MPI_Isend(sendTopRow.data(), cols, MPI_CHAR, rank - 1, 0, MPI_COMM_WORLD, &req[reqCount++]);
            MPI_Irecv(topGhostRow.data(), cols, MPI_CHAR, rank - 1, 1, MPI_COMM_WORLD, &req[reqCount++]);
        }

        // Send bottom row to next process and receive bottom ghost row from previous process
        if (rank < size - 1) {
            MPI_Isend(sendBottomRow.data(), cols, MPI_CHAR, rank + 1, 1, MPI_COMM_WORLD, &req[reqCount++]);
            MPI_Irecv(bottomGhostRow.data(), cols, MPI_CHAR, rank + 1, 0, MPI_COMM_WORLD, &req[reqCount++]);
        }


        // Wait for all communications to complete
        if (reqCount > 0) {
            MPI_Waitall(reqCount, req, MPI_STATUSES_IGNORE);
        }

        // Create a new grid for the next generation with extra rows for ghost cells
        gol::Grid nextGrid(localRows, cols);
        for (size_t r = 0; r < localRows; ++r) {
            for (size_t c = 0; c < cols; ++c) {
                int liveNeighbors = 0;
                for (int dr = -1; dr <= 1; ++dr) {
                    for (int dc = -1; dc <= 1; ++dc) {
                        if (dr == 0 && dc == 0) continue;
                        int nr = r + dr;
                        int nc = c + dc;
                        bool neighborAlive = false;
                        if (nc < 0 || nc >= static_cast<int>(cols)) continue; // Out of bounds horizontally
                        if (nr < 0) {
                            if (rank == 0) continue; // Top boundary
                            neighborAlive = topGhostRow[nc] != 0;
                        } else if (nr >= static_cast<int>(localRows)) {
                            if (rank == size - 1) continue; // Bottom boundary
                            neighborAlive = bottomGhostRow[nc] != 0;
                        } else {
                            neighborAlive = game.getGrid().getCell(nr, nc);
                        }
                        liveNeighbors += neighborAlive ? 1 : 0;
                    }
                }
                bool currentCell = game.getGrid().getCell(r, c);
                if (currentCell) {
                    nextGrid.setCell(r, c, liveNeighbors == 2 || liveNeighbors == 3);
                } else {
                    nextGrid.setCell(r, c, liveNeighbors == 3);
                }
            }
        }

        // Update the local grid
        game = gol::GameOfLife(std::move(nextGrid));

        // Gather the full grid to rank 0 for printing
        for (size_t r = 0; r < localRows; ++r) {
            for (size_t c = 0; c < cols; ++c) {
                localGridData[r * cols + c] = game.getGrid().getCell(r, c) ? 1 : 0;
            }
        }

        MPI_Gatherv(localGridData.data(), localRows * cols, MPI_CHAR,
                    fullGridData.data(), sendcounts.data(), displs.data(), MPI_CHAR, 0, MPI_COMM_WORLD);

    
        MPI_Barrier(MPI_COMM_WORLD);
    }

    // Gather the final grid to rank 0 to save to file
    for (size_t r = 0; r < localRows; ++r) {
        for (size_t c = 0; c < cols; ++c) {
            localGridData[r * cols + c] = game.getGrid().getCell(r, c) ? 1 : 0;
        }
    }

    MPI_Gatherv(localGridData.data(), localRows * cols, MPI_CHAR,
                fullGridData.data(), sendcounts.data(), displs.data(), MPI_CHAR, 0, MPI_COMM_WORLD);

    // Save the final grid to file (only rank 0)
    if (rank == 0) {
        gol::Grid finalGrid(rows, cols);
        for (size_t r = 0; r < rows; ++r) {
            for (size_t c = 0; c < cols; ++c) {
                finalGrid.setCell(r, c, fullGridData[r * cols + c] != 0);
            }
        }

        // Print the final grid to the terminal
        std::cout << "\nFinal state (after " << generations << " generations):\n";
        finalGrid.printGrid();
        
        // save to file
        std::ofstream outFile(outputFile);
        if (!outFile) {
            std::cerr << "Error: Unable to open output file: " << outputFile << "\n";
            MPI_Finalize();
            return 1;
        }
        for (size_t r = 0; r < rows; ++r) {
            for (size_t c = 0; c < cols; ++c) {
                outFile << (finalGrid.getCell(r, c) ? 'o' : '-');
                if (c != cols - 1) outFile << ' ';
            }
            outFile << '\n';
        }
        
        outFile.close();
        std::cout << "Final state saved to " << outputFile << "\n";
    }

    // Finalize MPI
    MPI_Finalize();
    return 0;
}