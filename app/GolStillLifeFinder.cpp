#include <iostream>
#include <vector>
#include <set>
#include <string>
#include <random>
#include <getopt.h>
#include <mpi.h>
#include "GolGrid.h"
#include "GameOfLife.h"

using namespace std;
using namespace gol;

// Message tags for MPI communication
enum MessageTag {
    TAG_STILL_LIFE = 1,  // Tag for sending a still life
    TAG_DONE = 2         // Tag for indicating a process has finished its trials
};

// Convert Grid to string for uniqueness check
string gridToString(const Grid& grid) {
    string s;
    for (int r = 0; r < grid.getRows(); r++) {
        for (int c = 0; c < grid.getCols(); c++) {
            s += grid.getCell(r, c) ? 'o' : '-';
        }
    }
    return s;
}

// Print Grid to output
void printGrid(const Grid& grid) {
    for (int r = 0; r < grid.getRows(); r++) {
        for (int c = 0; c < grid.getCols(); c++) {
            cout << (grid.getCell(r, c) ? 'o' : '-') << " ";
        }
        cout << endl;
    }
}

// Display help message
void printHelp() {
    cout << "Usage: mpirun -np <num_procs> ./GoLStillLifeFinder [options]\n"
         << "Options:\n"
         << "  --random <height> <width> <num_cells>  Set grid size and number of live cells\n"
         << "  --stillLifes <n>, -n <n>              Target number of still lifes to find\n"
         << "  --trials <t>                          Maximum number of trials\n"
         << "  --generations <g>, -g <g>             Maximum generations per trial\n"
         << "  --seed <s>, -s <s>                    Random seed\n"
         << "  --help, -h                            Show this help message\n";
}

int main(int argc, char* argv[]) {
    // Initialize MPI
    MPI_Init(&argc, &argv);
    int rank, size;
    MPI_Comm_rank(MPI_COMM_WORLD, &rank);
    MPI_Comm_size(MPI_COMM_WORLD, &size);

    // Command-line arguments
    int height = 0, width = 0, num_cells = 0;
    int target_still_lifes = 0;
    int max_trials = 0;
    int max_generations = 0;
    unsigned int seed = time(nullptr);
    bool seed_set = false;

    // Lead process (rank 0) parses arguments
    if (rank == 0) {
        struct option long_options[] = {
            {"random", required_argument, nullptr, 'r'},
            {"stillLifes", required_argument, nullptr, 'n'},
            {"trials", required_argument, nullptr, 't'},
            {"generations", required_argument, nullptr, 'g'},
            {"seed", required_argument, nullptr, 's'},
            {"help", no_argument, nullptr, 'h'},
            {nullptr, 0, nullptr, 0}
        };

        int opt;
        while ((opt = getopt_long(argc, argv, "n:t:g:s:h", long_options, nullptr)) != -1) {
            switch (opt) {
                case 'r': {
                    if (optind + 2 < argc) {
                        height = atoi(argv[optind - 1]);
                        width = atoi(argv[optind]);
                        num_cells = atoi(argv[optind + 1]);
                        optind += 2;
                    }
                    break;
                }
                case 'n':
                    target_still_lifes = atoi(optarg);
                    break;
                case 't':
                    max_trials = atoi(optarg);
                    break;
                case 'g':
                    max_generations = atoi(optarg);
                    break;
                case 's':
                    seed = atoi(optarg);
                    seed_set = true;
                    break;
                case 'h':
                    printHelp();
                    MPI_Finalize();
                    return 0;
                default:
                    printHelp();
                    MPI_Finalize();
                    return 1;
            }
        }

        // Validate arguments
        if (height <= 0 || width <= 0 || num_cells < 0 || target_still_lifes <= 0 || max_trials <= 0 || max_generations <= 0) {
            printHelp();
            MPI_Finalize();
            return 1;
        }
    }

    // Broadcast arguments to all processes
    MPI_Bcast(&height, 1, MPI_INT, 0, MPI_COMM_WORLD);
    MPI_Bcast(&width, 1, MPI_INT, 0, MPI_COMM_WORLD);
    MPI_Bcast(&num_cells, 1, MPI_INT, 0, MPI_COMM_WORLD);
    MPI_Bcast(&target_still_lifes, 1, MPI_INT, 0, MPI_COMM_WORLD);
    MPI_Bcast(&max_trials, 1, MPI_INT, 0, MPI_COMM_WORLD);
    MPI_Bcast(&max_generations, 1, MPI_INT, 0, MPI_COMM_WORLD);
    MPI_Bcast(&seed, 1, MPI_UNSIGNED, 0, MPI_COMM_WORLD);

    // Divide trials among processes
    int trials_per_process = max_trials / size;
    int remaining_trials = max_trials % size;
    int my_trials = trials_per_process + (rank < remaining_trials ? 1 : 0);

    // Adjust seed for each process to ensure different random grids
    unsigned int my_seed = seed + rank;

    // Each process runs its own trials
    int my_trial_count = 0;
    vector<MPI_Request> requests;
    bool should_terminate = false;

    while (my_trial_count < my_trials && !should_terminate) {
        my_trial_count++;
        if (rank == 0) {
            cout << "Process " << rank << " - Trial " << my_trial_count << ":\n";
        }

        // Generate a random grid
        Grid grid(height, width, num_cells, my_seed + my_trial_count);
        if (rank == 0) {
            cout << "Initial state:\n";
            printGrid(grid);
        }

        // Evolve the grid
        GameOfLife game(grid);
        bool found = false;
        for (int gen = 0; gen < max_generations; gen++) {
            Grid current = game.getGrid();
            game.takeStep();
            Grid next = game.getGrid();
            if (current.isEqual(next)) { // Found a still life
                string grid_str = gridToString(current);

                // Send the still life to the lead process
                MPI_Request req;
                MPI_Isend(grid_str.c_str(), grid_str.size() + 1, MPI_CHAR, 0, TAG_STILL_LIFE, MPI_COMM_WORLD, &req);
                requests.push_back(req);

                if (rank == 0) {
                    cout << "Found a still life at generation " << gen << ":\n";
                    printGrid(current);
                    cout << endl;
                }
                found = true;
                break;
            }
        }

        if (!found && rank == 0) {
            cout << "No still life found after " << max_generations << " generations.\n\n";
        }
    }

    // Notify lead process that this process is done
    MPI_Request done_req;
    int done_flag = 1;
    MPI_Isend(&done_flag, 1, MPI_INT, 0, TAG_DONE, MPI_COMM_WORLD, &done_req);
    requests.push_back(done_req);

    // Lead process (rank 0) collects still lifes and manages termination
    if (rank == 0) {
        set<string> unique_still_lifes;
        int processes_done = 0;
        int total_trials_completed = my_trial_count;

        while (processes_done < size && unique_still_lifes.size() < target_still_lifes) {
            MPI_Status status;
            MPI_Probe(MPI_ANY_SOURCE, MPI_ANY_TAG, MPI_COMM_WORLD, &status);

            if (status.MPI_TAG == TAG_STILL_LIFE) {
                // Receive a still life
                int count;
                MPI_Get_count(&status, MPI_CHAR, &count);
                vector<char> buffer(count);
                MPI_Recv(buffer.data(), count, MPI_CHAR, status.MPI_SOURCE, TAG_STILL_LIFE, MPI_COMM_WORLD, MPI_STATUS_IGNORE);

                string grid_str(buffer.data());
                if (unique_still_lifes.find(grid_str) == unique_still_lifes.end()) {
                    unique_still_lifes.insert(grid_str);

                    // Reconstruct grid for printing
                    Grid found_grid(height, width);
                    for (int r = 0; r < height; r++) {
                        for (int c = 0; c < width; c++) {
                            if (grid_str[r * width + c] == 'o') {
                                found_grid.setCell(r, c, true);
                            }
                        }
                    }
                    cout << "Unique still life found by process " << status.MPI_SOURCE << ":\n";
                    printGrid(found_grid);
                    cout << endl;
                }
            } else if (status.MPI_TAG == TAG_DONE) {
                // Receive done message
                int done_flag;
                MPI_Recv(&done_flag, 1, MPI_INT, status.MPI_SOURCE, TAG_DONE, MPI_COMM_WORLD, MPI_STATUS_IGNORE);
                processes_done++;
                total_trials_completed += (status.MPI_SOURCE == 0) ? 0 : (trials_per_process + (status.MPI_SOURCE < remaining_trials ? 1 : 0));
            }
        }

        // Print summary
        cout << "Summary:\n";
        cout << "Total trials: " << total_trials_completed << "\n";
        cout << "Unique still lifes found: " << unique_still_lifes.size() << "\n";
        if (unique_still_lifes.size() >= target_still_lifes) {
            cout << "Target number of still lifes reached.\n";
        } else {
            cout << "Maximum number of trials reached.\n";
        }
    }

    // Wait for all non-blocking sends to complete
    for (auto& req : requests) {
        MPI_Wait(&req, MPI_STATUS_IGNORE);
    }

    // Finalize MPI
    MPI_Finalize();
    return 0;
}