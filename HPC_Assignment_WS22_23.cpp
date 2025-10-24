#include <iostream>
#include <vector>
#include <mpi.h>
#include <cstdlib>
#include <ctime>
#include <iomanip>

using namespace std;

int main(int argc, char** argv) {
    MPI_Init(&argc, &argv);
    int rank, size;
    MPI_Comm_rank(MPI_COMM_WORLD, &rank);
    MPI_Comm_size(MPI_COMM_WORLD, &size);
    int actual_rows[size];
    const int rows = 10000;
    const int cols = 10000;
    int rows_per_rank[size];
    int rem = rows % size;
    int act = rows - rem;
    //This block of code calculates and stores the number of rows that each rank can handle.
    for (int i = 0; i < size; i++) {
        rows_per_rank[i] = act / size;
    }
    for (int i = 0; i < rem; i++) {
        rows_per_rank[i]++;
    }
    //The variable local_rows stores the value(number of rows + ghost rows) that each rank can handle.
    int local_rows = (rank == 0 || rank == size - 1) ? rows_per_rank[rank] + 1 : rows_per_rank[rank] + 2;
    int final_rows = rows_per_rank[rank];
    
    // This block of code calculates the distribution of rows among the ranks. The values
    // will be stored in the array actual_rows.
    for (int i = 0; i < size; i++)
    {
      if (i == 0)
      {
        actual_rows[i] = 0;
      }
      else
      {
        actual_rows[i] = actual_rows[i-1] +  rows_per_rank[i-1];
      }
    }

    vector<int> local_matrix(local_rows * cols, 0);
    vector<int> final_matrix(rows * cols, 0);
    //this rand function generates the random value in the cells(Either 0 or 1).
    srand(static_cast<unsigned int>(time(0)) + rank); 
    
    // This block of code stores the initial values in the vector local_matrix, except 
    // for the boundaries which always have the value 0.
    for (int i = 0; i < local_rows; ++i) {
        for (int j = 0; j < cols; ++j) {
             if ((rank == 0 && i == 0) || (rank == size - 1 && i == local_rows - 1)) {
                local_matrix[i * cols + j] = 0;
            }
            else if ((rank == 0 && i == local_rows-1) || (rank == size-1 && i == 0))
            {
              local_matrix[i * cols + j] = local_matrix[i * cols + j];
            }  
            else if (((i == 0 ) || (i == local_rows-1)))
            {
             local_matrix[i * cols + j] = local_matrix[i * cols + j];
            }
            else {
                if ((j ==0 ) || (j == cols -1))
                {
                local_matrix[i * cols + j] = 0;
                }
                else
                {
                local_matrix[i * cols + j] = rand() % 2;
                }
            }
        }
    }

    MPI_Request requests[4];
    MPI_Status statuses[4];

    double start_time = MPI_Wtime();
    // This block of code contains the non-blocking communication (MPI_Isend and MPI_Irecv)
    // which transfers data from one rank to another.
    for (int iter = 0; iter < 500; ++iter) {
        if(size > 1)
        {
            if (rank > 0) {
                MPI_Irecv(&local_matrix[0], cols, MPI_INT, rank - 1, 0, MPI_COMM_WORLD, &requests[0]);
                MPI_Isend(&local_matrix[cols], cols, MPI_INT, rank - 1, 0, MPI_COMM_WORLD, &requests[1]);
            }
            if (rank < size - 1) {
                MPI_Irecv(&local_matrix[(local_rows - 1) * cols], cols, MPI_INT, rank + 1, 0, MPI_COMM_WORLD, &requests[2]);
                MPI_Isend(&local_matrix[(local_rows - 2) * cols], cols, MPI_INT, rank + 1, 0, MPI_COMM_WORLD, &requests[3]);
        }}
        if (size > 1){
            if (rank > 0) {
                MPI_Wait(&requests[0], &statuses[0]);
                MPI_Wait(&requests[1], &statuses[1]);
            }
            if (rank < size - 1) {
                MPI_Wait(&requests[2], &statuses[2]);
                MPI_Wait(&requests[3], &statuses[3]);
            }
        }

        // This block of code checks whether each cell in the board has a value of 1 or 0 
        // by summing the values of its 6 neighbors.
        for (int i = 1; i < local_rows-1; ++i) {
            for (int j = 1; j < cols - 1; ++j) {
                int total = 0;
                if (rank == 0){
                if ((actual_rows[rank] + i) % 2 == 0) {
                    // The variable total stores the sum of the values of all 6 neighbors.
                    total = local_matrix[(i - 1) * cols + (j - 1)] + local_matrix[(i - 1) * cols + j] + local_matrix[i * cols + (j - 1)] +
                            local_matrix[i * cols + (j + 1)] + local_matrix[(i + 1) * cols + (j - 1)] + local_matrix[(i + 1) * cols + j];
                } else {
                    total = local_matrix[(i - 1) * cols + j] + local_matrix[(i - 1) * cols + (j + 1)] + local_matrix[i * cols + (j - 1)] +
                            local_matrix[i * cols + (j + 1)] + local_matrix[(i + 1) * cols + j] + local_matrix[(i + 1) * cols + (j + 1)];
                }
                // By comparing the total value with the value of the current cell, the current cell will be set to either 1 or 0.
                if (((local_matrix[i * cols + j] == 1) && (total > 3)) || ((local_matrix[i * cols + j] == 1) && (total < 2))) {
                   final_matrix[i * cols + j] = 0;
                } else if (((local_matrix[i * cols + j] == 1) && (total == 2)) || ((local_matrix[i * cols + j] == 1) && (total == 3))) {
                    final_matrix[i * cols + j] = 1;
                } else if ((local_matrix[i * cols + j] == 0) && (total == 3)) {
                    final_matrix[i * cols + j] = 1;
                } else {
                    final_matrix[i * cols + j] = 0;
                }
                }
                else{
                if (((actual_rows[rank] + i)-1) % 2 == 0) {
                    // The variable total stores the sum of the values of all 6 neighbors.
                    total = local_matrix[(i - 1) * cols + (j - 1)] + local_matrix[(i - 1) * cols + j] + local_matrix[i * cols + (j - 1)] +
                            local_matrix[i * cols + (j + 1)] + local_matrix[(i + 1) * cols + (j - 1)] + local_matrix[(i + 1) * cols + j];
                } else {
                    total = local_matrix[(i - 1) * cols + j] + local_matrix[(i - 1) * cols + (j + 1)] + local_matrix[i * cols + (j - 1)] +
                            local_matrix[i * cols + (j + 1)] + local_matrix[(i + 1) * cols + j] + local_matrix[(i + 1) * cols + (j + 1)];
                }
                // By comparing the total value with the value of the current cell, the current cell will be set to either 1 or 0.
                if (((local_matrix[i * cols + j] == 1) && (total > 3)) || ((local_matrix[i * cols + j] == 1) && (total < 2))) {
                    final_matrix[((i-1) * cols) + j] = 0;
                } else if (((local_matrix[i * cols + j] == 1) && (total == 2)) || ((local_matrix[i * cols + j] == 1) && (total == 3))) {
                    final_matrix[((i-1) * cols) + j] = 1;
                } else if ((local_matrix[i * cols + j] == 0) && (total == 3)) {
                   final_matrix[((i-1) * cols) + j] = 1;
                } else {
                    final_matrix[((i-1) * cols) + j] = 0;
                }    
                }
            }
        }
        // This block of code transfers the values from the vector final_matrix to local_matrix,
        // which is then used for the next iteration. 
        for (int i = 0; i < final_rows; ++i) {
            for (int j = 0; j < cols; ++j) {
            if (rank == 0)
                {
                    local_matrix[i * cols + j] = final_matrix[i * cols + j];
                }
            else if (rank == size -1)
                {
                    local_matrix[(i+1) * cols + j] = final_matrix[i * cols + j];
                }
            else
                {
                    local_matrix[(i+1) * cols + j] = final_matrix[i * cols + j];
                }
            }
        }

    }

    double end_time = MPI_Wtime();
    // Here, the time_taken variable calculates the time taken for a rank to finish its task.
    double time_taken = end_time - start_time; 
    cout << "Time taken by rank " << rank << " is: " << fixed << time_taken << setprecision(5) << " sec" << endl;

    MPI_Finalize();
    return 0;
}
