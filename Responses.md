# Responses

## 2.4 Running the application 
### Case i: Glider.txt for 26 Evolutions
**Command**:
```bash
./Golsimulator --file test/data/glider.txt --generations 26 --output glider_26.txt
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