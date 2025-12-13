<h3 align="center">🎲 Game of Life Simulation on Hexagonal Mesh (HPC Project)</h3>

]This repository contains the documentation for a High-Performance Computing (HPC) project focusing on Conway's Game of Life implemented on a non-standard **hexahedral (hexagonal) mesh**. The program was developed in C++.

The simulation was parallelized using **Message Passing Interface (MPI)** to evaluate strong and weak scaling performance on a cluster.

---

### 🎯 Project Goal

[cite_start]The primary aim was to create a Game of Life on a hexahedral mesh where each cell has **6 neighbors** instead of 9.

### 🛠️ Implementation Details

* **Language:** C++ [cite: 8]
* **Parallelization:** MPI [cite: 20]
* **Boundary Conditions:** The boundaries consist of dead cells (simpler), which will always be zero.
* **Communication:** Only **non-blocking communication** (`MPI_Isend` and `MPI_Irecv`) was used due to their advantages over blocking communication.
* **Data Handling:** A vector (`local_matrix`) containing ghost rows was initialized.
* **Grid Initialization:** The board, apart from the boundaries, was filled with random values (either 0 or 1).

### 📜 Rules for Hexagonal Grid

The following adapted rules were applied for the hexagonal mesh (6 neighbors):

1. **Birth:** Cells that have exactly three neighbors are born in the next time step.
2. **Survival:** Cells that have two or three living neighbors will survive to the next time step.
3. **Loneliness (Death):** Cells that only have one or no neighbors will die before the next time step.
4. **Overpopulation (Death):** Cells that have more than three neighbors will die before the next time step.

### 📊 Scaling Analysis

The project included comprehensive strong and weak scaling tests to analyze the program's efficiency and parallel performance.

#### I. Strong Scaling

* **Setup:** Fixed problem size of 10,000 rows and 10,000 columns, running for 500 iterations.
* **Metrics:** The time taken for each number of cores is the averaged value across the ranks used. [cite_start]Measured using MPI_Wtime().
* **Key Data Point:** Execution time decreased significantly as the number of cores increased (e.g., 1417.07 sec for 1 core vs. 51.01 sec for 40 cores).

#### II. Weak Scaling

* **Setup:** Each rank handles the same number of cells, so the vector size increases as the number of ranks increases.
* **Workloads Tested (500 iterations each):**
    * 1,000,000 cells per core 
    * ]3,000,000 cells per core
* **Observation:** The time taken for each number of cores is the averaged value across the ranks used. The results show the time taken is stable despite the increasing number of processors, indicating good weak scaling performance.
