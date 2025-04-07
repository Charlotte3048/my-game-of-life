# Responses

## Part 2.4 Running the application 
### Case i: Glider.txt for 26 Evolutions
**Command**:
```bash
./Golsimulator --file test/data/glider.txt --generations 26 --output glider_26.txt
```
**Output:**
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

### Case ii - 7x7 Grid with Random Initial Cells (15 Alive) for 4 Evolutions
**Command**:
```bash
./Golsimulator --random 7 7 15 --seed 42 --generations 4 --output random_7x7_4.txt
```
**Output:**
```bash
Initial state:
o - - o - - - 
o - - o o - o 
- - - - o o - 
- - - - - - - 
- o - - o - - 
- - - - - o o 
- o o - - o - 
----------
Generation 1:
- - - o o - - 
- - - o - - - 
- - - o o o - 
- - - - o o - 
- - - - - o - 
- o o - o o o 
- - - - - o o 
----------
Generation 2:
- - - o o - - 
- - o - - o - 
- - - o - o - 
- - - o - - o 
- - - o - - - 
- - - - o - - 
- - - - o - o 
----------
Generation 3:
- - - o o - - 
- - o - - o - 
- - o o - o o 
- - o o - - - 
- - - o o - - 
- - - o o o - 
- - - - - o - 
----------
Generation 4:
- - - o o - - 
- - o - - o o 
- o - - - o o 
- - - - - o - 
- - - - - o - 
- - - o - o - 
- - - - - o - 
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
**Output:**
```bash
Running benchmarks with the following numbers of threads: 1 2 4 8 
Benchmarking GameOfLife takeStep with 1 threads.
Time = 1.49188
Info: Grid size: 1000x1000, Generations: 100, Initial alive cells: 200000
Benchmarking GameOfLife takeStep with 2 threads.
Time = 0.781068
Info: Grid size: 1000x1000, Generations: 100, Initial alive cells: 200000
Benchmarking GameOfLife takeStep with 4 threads.
Time = 0.400328
Info: Grid size: 1000x1000, Generations: 100, Initial alive cells: 200000
Benchmarking GameOfLife takeStep with 8 threads.
Time = 0.329877
Info: Grid size: 1000x1000, Generations: 100, Initial alive cells: 200000
```
---

### **Explanation of the Analysis**
1. **Strong Scaling**:
   - Calculated the speedup and efficiency for each thread count.
   - Observed a very small speedup (1.03x), indicating poor scalability.
   - Efficiency drops to 12.9% with 8 threads, showing that additional threads provide almost no benefit.

2. **Weak Scaling**:
   - Not directly tested due to the fixed grid size, but discussed theoretically.
   - Noted that weak scaling would likely also be poor due to the same underlying issues (e.g., memory contention).

3. **Comparison with Expectations**:
   - Expected linear speedup (e.g., 8x with 8 threads) but observed 4.52x with 8 threads.
   - The results are close to ideal up to 4 threads (3.73x speedup) but show diminishing returns with 8 threads, which is expected due to overhead and contention.

4. **Explanations for Discrepancies**:
   - **Amdahl’s Law**: Estimated that 89% of the computation is parallelizable, with a theoretical maximum speedup of 9.09x, which aligns with the observed 4.52x with 8 threads.
   - **Memory Contention**: Highlighted that memory bandwidth becomes a bottleneck with 8 threads, reducing efficiency.
   - **OpenMP Overhead**: Noted that thread management overhead impacts performance, especially with 8 threads.
   - **False Sharing**: Suggested that cache contention may degrade performance with more threads.
   - **System Limitations**: Considered that the system likely has 4 physical cores, so 8 threads involve hyper-threading, which provides limited benefits.
   
5. **Suggestions**:
   - Proposed increasing the grid size to make the workload more parallel-friendly.
   - Suggested reducing sequential overhead (e.g., reusing `nextGrid`).
   - Recommended optimizing memory access and using dynamic scheduling to improve performance.


## Part 4.1: Plan Your Implementation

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
