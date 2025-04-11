# Responses

## Part 2.4 Running the GolSimulator application 
The application must be executed from the `build/bin/` directory because the file paths in the code are relative to this directory.
### Case i: Glider.txt for 26 Evolutions
**Command**:
```bash
./Golsimulator --file test/data/glider.txt --generations 26 --output glider_26.txt
```
**Output**:
```bash
Initial state:
- - - - - - - - - - 
- - o - - - - - - - 
o - o - - - - - - - 
- o o - - - - - - - 
- - - - - - - - - - 
- - - - - - - - - - 
- - - - - - - - - - 
- - - - - - - - - - 
- - - - - - - - - - 
- - - - - - - - - - 
----------
Generation 1:
- - - - - - - - - - 
- o - - - - - - - - 
- - o o - - - - - - 
- o o - - - - - - - 
- - - - - - - - - - 
- - - - - - - - - - 
- - - - - - - - - - 
- - - - - - - - - - 
- - - - - - - - - - 
- - - - - - - - - - 
----------
Generation 2:
- - - - - - - - - - 
- - o - - - - - - - 
- - - o - - - - - - 
- o o o - - - - - - 
- - - - - - - - - - 
- - - - - - - - - - 
- - - - - - - - - - 
- - - - - - - - - - 
- - - - - - - - - - 
- - - - - - - - - - 
----------
[...]
Generation 26:
- - - - - - - - - - 
- - - - - - - - - - 
- - - - - - - - - - 
- - - - - - - - - - 
- - - - - - - - - - 
- - - - - - - - - - 
- - - - - - - - - - 
- - - - - - - - o - 
- - - - - - - - - o 
- - - - - - - o o o 
----------
Final state saved to ../../output/glider_26.txt
```

### Case ii - 7x7 Grid with Random Initial Cells (15 Alive) for 4 Evolutions2
**Command**:
```bash
./Golsimulator --random 7 7 15 --seed 20 --generations 4 --output random_7x7_4.txt
```
**Output**:
```bash
Initial state:
o - - - o - o 
- - - o - o - 
- - - - o - - 
o - - - - - - 
- - - - - o o 
- - o o o o o 
- - - - - - o 

----------
Generation 1:
- - - - o o - 
- - - o - o - 
- - - - o - - 
- - - - - o - 
- - - o - - o 
- - - o o - - 
- - - o o - o 

----------
Generation 2:
- - - - o o - 
- - - o - o - 
- - - - o o - 
- - - - o o - 
- - - o - o - 
- - o - - - - 
- - - o o o - 

----------
Generation 3:
- - - - o o - 
- - - o - - o 
- - - o - - o 
- - - o - - o 
- - - o - o - 
- - o - - o - 
- - - o o - - 

----------
Generation 4:
- - - - o o - 
- - - o - - o 
- - o o o o o 
- - o o - o o 
- - o o - o o 
- - o - - o - 
- - - o o - - 

----------
Final state saved to ../../output/random_7x7_4.txt
```

---

### **Summary**
- **Case i**: Documented the command, console output, and output file for running the glider pattern for 26 generations. The glider moves diagonally across the 10x10 grid, and the final state matches the expected position after 26 generations.
- **Case ii**: Documented the command, console output (including the starting grid), and output file for a 7x7 grid with 15 random alive cells (seed 42) for 4 generations. The seed 42 ensures reproducibility for later use.

## Part 3.2: Benchmarking

### Benchmark Results
**Command**:
```bash
./build/bin/GolBenchmarks --numthreads 1,2,4,8
```
**Output**:
```bash
Running benchmarks with the following numbers of threads: 1 2 4 8 
Benchmarking GameOfLife takeStep with 1 threads.
Time = 0.985487
Info: Grid size: 1000x1000, Generations: 100, Initial alive cells: 200000
Benchmarking GameOfLife takeStep with 2 threads.
Time = 0.50694
Info: Grid size: 1000x1000, Generations: 100, Initial alive cells: 200000
Benchmarking GameOfLife takeStep with 4 threads.
Time = 0.273359
Info: Grid size: 1000x1000, Generations: 100, Initial alive cells: 200000
Benchmarking GameOfLife takeStep with 8 threads.
Time = 0.211379
Info: Grid size: 1000x1000, Generations: 100, Initial alive cells: 200000
```
---

### Analysis

#### 1. Strong Scaling
- **Speedup** and **Efficiency**:
  | Threads | Time (s)  | Speedup | Efficiency |
  |---------|-----------|---------|------------|
  | 1       | 0.985487  | 1.00    | 100%       |
  | 2       | 0.50694   | 1.94    | 97.2%      |
  | 4       | 0.273359  | 3.60    | 90.1%      |
  | 8       | 0.211379  | 4.66    | 58.3%      |
- Speedup reaches 4.66x with 8 threads, but efficiency drops to 58.3%, showing diminishing returns.

#### 2. Weak Scaling
- Not directly tested (fixed grid size). Theoretically, weak scaling may also be limited by memory contention and OpenMP overhead, similar to strong scaling.

#### 3. Comparison with Expectations
- **Expected**: Linear speedup (e.g., 8x with 8 threads, time = 0.123186s).
- **Observed**: 4.66x speedup with 8 threads, close to ideal up to 4 threads (3.60x), but sublinear with 8 threads due to overheads.

#### 4. Explanations for Discrepancies
- **Amdahl’s Law**: Estimated 10.24% sequential fraction, limiting maximum speedup to 9.77x. Observed 4.66x aligns with this.
- **Memory Contention**: 8 threads cause memory bandwidth bottlenecks.
- **OpenMP Overhead**: Thread management overhead increases with 8 threads.
- **False Sharing**: Adjacent cell updates cause cache contention.
- **System Limits**: Likely 4 physical cores; 8 threads use hyper-threading, offering limited gains.

#### 5. Suggestions
- Increase grid size (e.g., 2000×2000) to improve parallel workload.
- Reuse `nextGrid` across generations to reduce sequential overhead.
- Use `schedule(dynamic)` to balance workload:
  ```cpp
  #pragma omp parallel for collapse(2) schedule(dynamic, 16)
  ```
- Optimize memory access (e.g., process grid in blocks) to reduce contention and false sharing.


## Part 4.1: Plan Your MPI Implementation

### Approach 1: 1D Row-wise Division
- **Description**: Divide the grid into `P` horizontal strips, where each process handles `rows / P` rows of the grid.
- **Division**:
  - Grid size: `rows` × `cols`.
  - Number of processes: `P`.
  - Each process gets `rows / P` rows.
  - Example: For a 1000×1000 grid with `P = 4`, each process handles 250 rows.
- **Communication**:
  - Each process needs the last row of the process above it and the first row of the process below it to compute the boundary rows of its subgrid.
  - **Messages**:
    - Each process (except the first and last) sends 2 messages: its first row to the previous process and its last row to the next process.
    - Process 0 sends 1 message (to process 1), and process `P-1` sends 1 message (to process `P-2`).
    - Total messages: `2P - 2`.
  - **Size of Messages**:
    - Each message is one row of `cols` cells.
    - Assuming each cell is 1 byte (boolean), each message is `cols` bytes.
    - Total data sent per process (except first/last): `2 * cols` bytes.
  - **Total Communication**:
    - Total data sent: `(2P - 2) * cols` bytes.
  - **Example (1000×1000 grid, P = 4)**:
    - Messages: `2 * 4 - 2 = 6`.
    - Data per process: `2 * 1000 = 2000` bytes.
    - Total data: `6 * 1000 = 6000` bytes.

### Approach 2: 2D Block Division
- **Description**: Divide the grid into a 2D grid of `Px × Py` blocks, where `P = Px * Py`. Each process handles a subgrid of size `(rows / Px) × (cols / Py)`.
- **Division**:
  - Grid size: `rows` × `cols`.
  - Number of processes: `P = Px * Py`.
  - Each process gets a subgrid of size `(rows / Px) × (cols / Py)`.
  - Example: For a 1000×1000 grid with `P = 4`, use `Px = 2`, `Py = 2`. Each process handles a 500×500 subgrid.
- **Communication**:
  - Each process needs boundary data from up to 8 neighbors: up, down, left, right, and the four diagonal neighbors (for corner cells).
  - **Messages**:
    - Row exchanges: 2 messages (up and down, unless on boundary), each with `cols / Py` cells.
    - Column exchanges: 2 messages (left and right, unless on boundary), each with `rows / Px` cells.
    - Corner exchanges: 4 messages (diagonal neighbors), each with 1 cell.
    - Total messages per process: Up to 8.
    - Total messages across all processes: Approximately `8 * P` (some boundary processes send fewer).
  - **Size of Messages**:
    - Row messages: `cols / Py` bytes.
    - Column messages: `rows / Px` bytes.
    - Corner messages: 1 byte each.
    - Total data per process (interior): `2 * (cols / Py) + 2 * (rows / Px) + 4` bytes.
  - **Total Communication**:
    - Total data sent: `P * [2 * (cols / Py) + 2 * (rows / Px) + 4]` bytes.
  - **Example (1000×1000 grid, P = 4, Px = 2, Py = 2)**:
    - Messages: `8 * 4 = 32` (approximate).
    - Data per process: `2 * (1000 / 2) + 2 * (1000 / 2) + 4 = 2004` bytes.
    - Total data: `4 * 2004 = 8016` bytes.

### Comparison
| **Approach**       | **Messages per Step** | **Data per Process**                     | **Total Data Sent**                     |
|---------------------|-----------------------|------------------------------------------|-----------------------------------------|
| 1D Row-wise         | `2P - 2`             | `2 * cols` bytes                        | `(2P - 2) * cols` bytes               |
| 2D Block (Px×Py)    | `~8P`                | `2 * (cols / Py) + 2 * (rows / Px) + 4` bytes | `P * [2 * (cols / Py) + 2 * (rows / Px) + 4]` bytes |

### Selected Approach: 1D Row-wise Division
  - **Simplicity**: The 1D row-wise division is easier to implement, requiring communication only with up to 2 neighbors per process, compared to up to 8 neighbors in the 2D approach.
  - **Fewer Messages**: The 1D approach sends fewer messages (`2P - 2` vs. `~8P`), reducing communication overhead, which is significant in distributed memory systems where communication is expensive.
  - **Lower Communication Volume**: For a small number of processes (e.g., `P = 4`), the 1D approach sends less total data (6000 bytes vs. 8016 bytes in the example), making it more efficient.
  - **Scalability**: The 1D approach scales well for a small number of processes and square grids. However, for very wide grids or a large number of processes, the 2D approach might be more efficient by distributing columns as well, reducing the per-process communication volume.
  - **Conclusion**: Given the simplicity, fewer messages, and lower communication volume for typical grid sizes in this assignment, the 1D row-wise division is the preferred choice.


## Part 4.5: Running the MPI application
The MPI application must be executed from the `build/bin/` directory because the file paths in the code are relative to this directory.
### Case i: Glider.txt for 26 Evolutions
**Command**:
```bash
mpirun -np 2 ./GolSimulatorMPI --file test/data/glider.txt --generations 26 --output glider_26_mpi.txt
```
**Output**:
```bash
Initial state:
- - - - - - - - - - 
- - o - - - - - - - 
o - o - - - - - - - 
- o o - - - - - - - 
- - - - - - - - - - 
- - - - - - - - - - 
- - - - - - - - - - 
- - - - - - - - - - 
- - - - - - - - - - 
- - - - - - - - - - 


Final state (after 26 generations):
- - - - - - - - - - 
- - - - - - - - - - 
- - - - - - - - - - 
- - - - - - - - - - 
- - - - - - - - - - 
- - - - - - - - - - 
- - - - - - - - - - 
- - - - - - - - o - 
- - - - - - - - - o 
- - - - - - - o o o 
```
### Case ii: 7×7 Grid with Same Seed 42 as Section 2.4
**Command**:
```bash
mpirun -np 4 ./GolSimulatorMPI --random 7 7 15 --seed 20 --generations 4 --output random_7x7_4_mpi.txt
```
**Output**:
```bash
Initial state:
o - - - o - o 
- - - o - o - 
- - - - o - - 
o - - - - - - 
- - - - - o o 
- - o o o o o 
- - - - - - o 


Final state (after 4 generations):
- - - - o o - 
- - - o - - o 
- - o o o o o 
- - o o - o o 
- - o o - o o 
- - o - - o - 
- - - o o - - 

Final state saved to ../../output/random_7x7_4_mpi.txt
```

Verify MPI application has the same output as the non-parallel app:
**Command**:
```bash
diff ../../output/random_7x7_4_mpi.txt ../../output/random_7x7_4.txt
```

**Output**:
None, which indicates that MPI application has the same output as the non-parallel app according to random seed 42.



### Case iii: p138-Oscillator (69 Generations)
**Command**:
```bash
mpirun -np 2 ./GolSimulatorMPI --file test/data/p138_oscillators.txt --generations 69 --output p138_69_mpi.txt
```

**Output**:
```bash
Initial state:
- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - 
- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - 
- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - 
- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - 
- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - 
- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - 
- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - 
- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - 
- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - 
- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - 
- - - - - - - - - - - - - - - - - o o o - - - - - - - - - - - - - - - 
- - - - - - - - - - - - - - - - o - - o - - - - - - - - - - - - - - - 
- - - - - - - - - - - - - - - - - o - - - o - - - - - - - - - - - - - 
- - - - - - - - - - - - o - - - - - o o o - - - - - - - - - - - - - - 
- - - - - - - - - - - - - o - - - - - o - - - - - - - - - - - - - - - 
- - - - - - - - - - o o - o o - - - - - - - - - - - - - - - - - - - - 
- - - - - - - - - - o - - o - - - - - - - - - o - - - - - - - - - - - 
- - - - - - - - - - o - o - - - - - - - - - o - o - - - - - - - - - - 
- - - - - - - - - - - o - - - - - - - - - o - - o - - - - - - - - - - 
- - - - - - - - - - - - - - - - - - - - o o - o o - - - - - - - - - - 
- - - - - - - - - - - - - - - o - - - - - o - - - - - - - - - - - - - 
- - - - - - - - - - - - - - o o o - - - - - o - - - - - - - - - - - - 
- - - - - - - - - - - - - o - - - o - - - - - - - - - - - - - - - - - 
- - - - - - - - - - - - - - - o - - o - - - - - - - - - - - - - - - - 
- - - - - - - - - - - - - - - o o o - - - - - - - - - - - - - - - - - 
- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - 
- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - 
- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - 
- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - 
- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - 
- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - 
- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - 
- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - 
- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - 


Final state (after 69 generations):
- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - 
- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - 
- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - 
- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - 
- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - 
- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - 
- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - 
- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - 
- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - 
- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - 
- - - - - - - - - - - - - - - o o o - - - - - - - - - - - - - - - - - 
- - - - - - - - - - - - - - - o - - o - - - - - - - - - - - - - - - - 
- - - - - - - - - - - - - o - - - o - - - - - - - - - - - - - - - - - 
- - - - - - - - - - - - - - o o o - - - - - o - - - - - - - - - - - - 
- - - - - - - - - - - - - - - o - - - - - o - - - - - - - - - - - - - 
- - - - - - - - - - - - - - - - - - - - o o - o o - - - - - - - - - - 
- - - - - - - - - - - o - - - - - - - - - o - - o - - - - - - - - - - 
- - - - - - - - - - o - o - - - - - - - - - o - o - - - - - - - - - - 
- - - - - - - - - - o - - o - - - - - - - - - o - - - - - - - - - - - 
- - - - - - - - - - o o - o o - - - - - - - - - - - - - - - - - - - - 
- - - - - - - - - - - - - o - - - - - o - - - - - - - - - - - - - - - 
- - - - - - - - - - - - o - - - - - o o o - - - - - - - - - - - - - - 
- - - - - - - - - - - - - - - - - o - - - o - - - - - - - - - - - - - 
- - - - - - - - - - - - - - - - o - - o - - - - - - - - - - - - - - - 
- - - - - - - - - - - - - - - - - o o o - - - - - - - - - - - - - - - 
- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - 
- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - 
- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - 
- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - 
- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - 
- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - 
- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - 
- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - 
- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - 
```
### Case iv: p138-Oscillator (138 Generations)
**Command**:
```bash
mpirun -np 2 ./GolSimulatorMPI --file test/data/p138_oscillators.txt --generations 138 --output p138_138_mpi.txt
```

**Output**:
```bash
Initial state:
- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - 
- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - 
- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - 
- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - 
- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - 
- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - 
- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - 
- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - 
- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - 
- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - 
- - - - - - - - - - - - - - - - - o o o - - - - - - - - - - - - - - - 
- - - - - - - - - - - - - - - - o - - o - - - - - - - - - - - - - - - 
- - - - - - - - - - - - - - - - - o - - - o - - - - - - - - - - - - - 
- - - - - - - - - - - - o - - - - - o o o - - - - - - - - - - - - - - 
- - - - - - - - - - - - - o - - - - - o - - - - - - - - - - - - - - - 
- - - - - - - - - - o o - o o - - - - - - - - - - - - - - - - - - - - 
- - - - - - - - - - o - - o - - - - - - - - - o - - - - - - - - - - - 
- - - - - - - - - - o - o - - - - - - - - - o - o - - - - - - - - - - 
- - - - - - - - - - - o - - - - - - - - - o - - o - - - - - - - - - - 
- - - - - - - - - - - - - - - - - - - - o o - o o - - - - - - - - - - 
- - - - - - - - - - - - - - - o - - - - - o - - - - - - - - - - - - - 
- - - - - - - - - - - - - - o o o - - - - - o - - - - - - - - - - - - 
- - - - - - - - - - - - - o - - - o - - - - - - - - - - - - - - - - - 
- - - - - - - - - - - - - - - o - - o - - - - - - - - - - - - - - - - 
- - - - - - - - - - - - - - - o o o - - - - - - - - - - - - - - - - - 
- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - 
- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - 
- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - 
- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - 
- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - 
- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - 
- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - 
- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - 
- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - 


Final state (after 138 generations):
- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - 
- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - 
- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - 
- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - 
- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - 
- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - 
- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - 
- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - 
- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - 
- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - 
- - - - - - - - - - - - - - - - - o o o - - - - - - - - - - - - - - - 
- - - - - - - - - - - - - - - - o - - o - - - - - - - - - - - - - - - 
- - - - - - - - - - - - - - - - - o - - - o - - - - - - - - - - - - - 
- - - - - - - - - - - - o - - - - - o o o - - - - - - - - - - - - - - 
- - - - - - - - - - - - - o - - - - - o - - - - - - - - - - - - - - - 
- - - - - - - - - - o o - o o - - - - - - - - - - - - - - - - - - - - 
- - - - - - - - - - o - - o - - - - - - - - - o - - - - - - - - - - - 
- - - - - - - - - - o - o - - - - - - - - - o - o - - - - - - - - - - 
- - - - - - - - - - - o - - - - - - - - - o - - o - - - - - - - - - - 
- - - - - - - - - - - - - - - - - - - - o o - o o - - - - - - - - - - 
- - - - - - - - - - - - - - - o - - - - - o - - - - - - - - - - - - - 
- - - - - - - - - - - - - - o o o - - - - - o - - - - - - - - - - - - 
- - - - - - - - - - - - - o - - - o - - - - - - - - - - - - - - - - - 
- - - - - - - - - - - - - - - o - - o - - - - - - - - - - - - - - - - 
- - - - - - - - - - - - - - - o o o - - - - - - - - - - - - - - - - - 
- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - 
- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - 
- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - 
- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - 
- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - 
- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - 
- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - 
- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - 
- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - 
```
Verify equivalent:
**Command**:
```bash
diff ../../test/data/p138_oscillators.txt ../../output/p138_138_mpi.txt
```
**Output**:
None, which indicates that the resulting grid after 138 evolutions is equivalent to the input.


## Part 5.2: Applying Parallelisation in GolStillLifeFinder

**Implementation**:
- Modified `GoLStillLifeFinder` to a parallel version using MPI.
- **Task Distribution**:
  - Total trials (`max_trials`) are evenly divided among all processes.
  - Each process runs its own trials independently, generating random grids using a unique seed (`seed + rank`).
- **Communication**:
  - Each process sends found still lifes to the lead process (rank 0) using `MPI_Isend` with tag `TAG_STILL_LIFE`.
  - Each process sends a done message to the lead process using `MPI_Isend` with tag `TAG_DONE` when it finishes its trials.
  - Lead process uses `MPI_Probe` and `MPI_Recv` to dynamically receive messages.
- **Lead Process**:
  - Collects still lifes, checks uniqueness using a `set<string>`, and prints unique still lifes.
  - Tracks the number of processes that have finished and the total trials completed.
  - Terminates when either the target number of unique still lifes is reached or all processes have completed their trials.
- **Reproducibility**:
  - Ensured each process generates different random grids by adjusting the seed with the process rank.
  - Behavior of each process is reproducible if a seed is specified.

**Test Case: Finding Three Still Lifes with 4 Processes**
- **Command**:
  ```bash
  mpirun -np 4 ./GoLStillLifeFinder --random 4 4 4 --stillLifes 3 --trials 10 --generations 20 --seed 20
  ```
- **Output**:
  ```bash
  Process 0 - Trial 1:
  Initial state:
  - - o o 
  - - o - 
  o - - - 
  - - - - 
  Found a still life at generation 5:
  - - - - 
  - - - - 
  - - - - 
  - - - - 

  Process 0 - Trial 2:
  Initial state:
  - - o o 
  - - o - 
  - - - - 
  - - - o 
  Found a still life at generation 1:
  - - o o 
  - - o o 
  - - - - 
  - - - - 

  Process 0 - Trial 3:
  Initial state:
  - - - - 
  - - o - 
  - - o - 
  o - - o 
  No still life found after 20 generations.

  Unique still life found by process 0:
  - - - - 
  - - - - 
  - - - - 
  - - - - 

  Unique still life found by process 0:
  - - o o 
  - - o o 
  - - - - 
  - - - - 

  Unique still life found by process 3:
  - - - - 
  o o - - 
  o o - - 
  - - - - 

  Summary:
  Total trials: 3
  Unique still lifes found: 3
  Target number of still lifes reached.
  ```


### Screenshot of Still Lifes
![Screenshot of found still lifes](output/still_lifes.png "Still Lifes on a 4x4 Grid")

### Analysis of Still Lifes on a 4×4 Grid

- **Total Unique Still Lifes Found**: 3
- **Possible Other Still Lifes**:
  - **Tub**:
    ```
    - o - -
    o - o -
    - o - -
    - - - -
    ```
  - **Boat**:
    ```
    o o - -
    o - o -
    - o - -
    - - - -
    ```
  - **Ship**:
    ```
    o o - -
    o - o -
    - o o -
    - - - -
    ```
  - **Loaf**:
    ```
    - o - -
    o - o -
    - o o -
    - - - -
    ```
  - **Beehive**:
    ```
    - o o -
    o - - o
    - o o -
    - - - -
    ```
- **Impact of Periodic Boundary Conditions**:
  - The program uses periodic boundary conditions, meaning the grid wraps around (e.g., the left neighbor of (0,0) is (0,3)).
  - This can create still lifes that wouldn't exist in an infinite grid. For example, the third still life found may rely on the periodic boundaries to remain stable.
- **Likelihood of Finding More Still Lifes**:
  - The program found 3 unique still lifes, but there are likely more (e.g., Tub, Boat, Ship, Loaf).
  - Increasing `max_trials` or trying different `num_cells` values (e.g., 2, 4, 6) could help find additional still lifes.
  - Some still lifes may require specific initial configurations that are unlikely to occur through random initialization.


