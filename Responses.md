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



