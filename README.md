<h3 align="center">🎲 Game of Life Simulation on Hexagonal Mesh (HPC Project)</h3>

[cite_start]This repository contains the documentation for a High-Performance Computing (HPC) project focusing on Conway's Game of Life implemented on a non-standard **hexahedral (hexagonal) mesh**[cite: 4, 12]. [cite_start]The program was developed in C++[cite: 8].

[cite_start]The simulation was parallelized using **Message Passing Interface (MPI)** to evaluate strong and weak scaling performance on a cluster[cite: 4, 20].

---

### 🎯 Project Goal

[cite_start]The primary aim was to create a Game of Life on a hexahedral mesh where each cell has **6 neighbors** instead of 9[cite: 12].

### 🛠️ Implementation Details

* [cite_start]**Language:** C++ [cite: 8]
* [cite_start]**Parallelization:** MPI [cite: 20]
* [cite_start]**Boundary Conditions:** The boundaries consist of dead cells (simpler), which will always be zero[cite: 20, 26].
* [cite_start]**Communication:** Only **non-blocking communication** (`MPI_Isend` and `MPI_Irecv`) was used due to their advantages over blocking communication[cite: 31].
* [cite_start]**Data Handling:** A vector (`local_matrix`) containing ghost rows was initialized[cite: 25].
* [cite_start]**Grid Initialization:** The board, apart from the boundaries, was filled with random values (either 0 or 1)[cite: 26].

### 📜 Rules for Hexagonal Grid

The following adapted rules were applied for the hexagonal mesh (6 neighbors):

1.  [cite_start]**Birth:** Cells that have exactly three neighbors are born in the next time step[cite: 15].
2.  [cite_start]**Survival:** Cells that have two or three living neighbors will survive to the next time step[cite: 16].
3.  [cite_start]**Loneliness (Death):** Cells that only have one or no neighbors will die before the next time step[cite: 17].
4.  [cite_start]**Overpopulation (Death):** Cells that have more than three neighbors will die before the next time step[cite: 18, 19].

### 📊 Scaling Analysis

The project included comprehensive strong and weak scaling tests to analyze the program's efficiency and parallel performance.

#### I. Strong Scaling

* [cite_start]**Setup:** Fixed problem size of 10,000 rows and 10,000 columns, running for 500 iterations[cite: 36, 43, 44, 45].
* [cite_start]**Metrics:** The time taken for each number of cores is the averaged value across the ranks used[cite: 37]. [cite_start]Measured using `MPI_Wtime()`[cite: 35].
* [cite_start]**Key Data Point:** Execution time decreased significantly as the number of cores increased (e.g., 1417.07 sec for 1 core vs. 51.01 sec for 40 cores)[cite: 52, 111].

#### II. Weak Scaling

* [cite_start]**Setup:** Each rank handles the same number of cells, so the vector size increases as the number of ranks increases[cite: 119, 120].
* **Workloads Tested (500 iterations each):**
    * [cite_start]1,000,000 cells per core [cite: 121, 124]
    * [cite_start]3,000,000 cells per core [cite: 121, 125]
* [cite_start]**Observation:** The time taken for each number of cores is the averaged value across the ranks used[cite: 122]. The results show the time taken is stable despite the increasing number of processors, indicating good weak scaling performance.
