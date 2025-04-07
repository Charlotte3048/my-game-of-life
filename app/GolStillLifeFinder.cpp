#include <mpi.h>
#include <omp.h>
#include <iostream>
#include <vector>
#include <set>
#include <string>
#include <random>
#include <cstdlib>
#include <getopt.h>

using namespace std;

// Grid class to represent the Game of Life grid
class Grid {
public:
    vector<vector<char>> cells;
    int height, width;

    Grid(int h, int w) : height(h), width(w) {
        cells = vector<vector<char>>(h, vector<char>(w, '-'));
    }

    // Randomly initialize the grid with a specified number of live cells
    void randomize(int num_cells, unsigned int seed) {
        mt19937 rng(seed);
        uniform_int_distribution<int> dist_h(0, height - 1);
        uniform_int_distribution<int> dist_w(0, width - 1);

        int placed = 0;
        while (placed < num_cells) {
            int r = dist_h(rng), c = dist_w(rng);
            if (cells[r][c] == '-') {
                cells[r][c] = 'o';
                placed++;
            }
        }
    }

    // Compute the next generation of the grid
    Grid nextGeneration() {
        Grid next(height, width);
        for (int r = 0; r < height; r++) {
            for (int c = 0; c < width; c++) {
                int live_neighbors = countNeighbors(r, c);
                if (cells[r][c] == 'o') {
                    next.cells[r][c] = (live_neighbors == 2 || live_neighbors == 3) ? 'o' : '-';
                } else {
                    next.cells[r][c] = (live_neighbors == 3) ? 'o' : '-';
                }
            }
        }
        return next;
    }

    // Count the number of live neighbors for a cell
    int countNeighbors(int r, int c) {
        int count = 0;
        for (int dr = -1; dr <= 1; dr++) {
            for (int dc = -1; dc <= 1; dc++) {
                if (dr == 0 && dc == 0) continue;
                int nr = (r + dr + height) % height;
                int nc = (c + dc + width) % width;
                if (cells[nr][nc] == 'o') count++;
            }
        }
        return count;
    }

    // Convert the entire grid to a string for uniqueness comparison
    string toString() const {
        string s;
        for (int r = 0; r < height; r++) {
            for (int c = 0; c < width; c++) {
                s += cells[r][c];
            }
        }
        return s;
    }

    // Print the grid
    void print() const {
        for (int r = 0; r < height; r++) {
            for (int c = 0; c < width; c++) {
                cout << cells[r][c] << " ";
            }
            cout << endl;
        }
    }

    // Check if two grids are identical (used to detect still lifes and uniqueness)
    bool operator==(const Grid& other) const {
        return toString() == other.toString();
    }
};

// Display help message
void printHelp() {
    cout << "Usage: ./GoLStillLifeFinder [options]\n"
         << "Options:\n"
         << "  --random <height> <width> <num_cells>  Set grid size and number of live cells\n"
         << "  --stillLifes <n>, -n <n>              Target number of still lifes to find\n"
         << "  --trials <t>                          Maximum number of trials\n"
         << "  --generations <g>, -g <g>             Maximum generations per trial\n"
         << "  --seed <s>, -s <s>                    Random seed\n"
         << "  --help, -h                            Show this help message\n";
}

int main(int argc, char* argv[]) {
    int height = 0, width = 0, num_cells = 0;
    int target_still_lifes = 0;
    int max_trials = 0;
    int max_generations = 0;
    unsigned int seed = time(nullptr);
    bool seed_set = false;

    // Parse command-line arguments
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
                return 0;
            default:
                printHelp();
                return 1;
        }
    }

    // Validate arguments
    if (height <= 0 || width <= 0 || num_cells < 0 || target_still_lifes <= 0 || max_trials <= 0 || max_generations <= 0) {
        printHelp();
        return 1;
    }

    // Store unique still lifes (using the entire grid state)
    set<string> unique_still_lifes;
    int trial_count = 0;

    // Run trials until we find the target number of still lifes or reach max trials
    while (trial_count < max_trials && unique_still_lifes.size() < target_still_lifes) {
        trial_count++;
        cout << "Trial " << trial_count << ":\n";

        // Generate a random grid
        Grid grid(height, width);
        grid.randomize(num_cells, seed + trial_count); // Use a different seed for each trial
        cout << "Initial state:\n";
        grid.print();

        // Evolve the grid
        bool found = false;
        for (int gen = 0; gen < max_generations; gen++) {
            Grid next = grid.nextGeneration();
            if (grid == next) { // Check if the ENTIRE grid is a still life
                string grid_str = grid.toString();
                if (unique_still_lifes.find(grid_str) == unique_still_lifes.end()) {
                    unique_still_lifes.insert(grid_str);
                    cout << "Found unique still life (entire grid unchanged) at generation " << gen << ":\n";
                    grid.print();
                    cout << endl;
                } else {
                    cout << "Found a still life at generation " << gen << ", but it is not unique.\n";
                }
                found = true;
                break;
            }
            grid = next;
        }

        if (!found) {
            cout << "No still life found after " << max_generations << " generations.\n\n";
        }
    }

    // Print summary
    cout << "Summary:\n";
    cout << "Total trials: " << trial_count << "\n";
    cout << "Unique still lifes found: " << unique_still_lifes.size() << "\n";
    if (unique_still_lifes.size() >= target_still_lifes) {
        cout << "Target number of still lifes reached.\n";
    } else {
        cout << "Maximum number of trials reached.\n";
    }

    return 0;
}