
#include <mpi.h>
#include <iostream>
#include <fstream>
#include <vector>
#include <iomanip>
#include <cstdlib>

static int readMatrices(std::vector<double>& A, std::vector<double>& B) {
    std::ifstream fin("Input.txt");
    if (!fin) {
        std::cerr << "[rank 0] Ошибка: не удалось открыть Input.txt\n";
        return -1;
    }

    int n;
    fin >> n;

    if (n <= 0) {
        std::cerr << "[rank 0] Ошибка: некорректный размер матрицы N=" << n << "\n";
        return -1;
    }

    A.resize(static_cast<size_t>(n) * n);
    B.resize(static_cast<size_t>(n) * n);

    for (auto& v : A) fin >> v;
    for (auto& v : B) fin >> v;

    fin.close();
    return n;
}

static void writeResult(const std::vector<double>& C, int n,
                        double elapsed, int numProcs) {
    std::ofstream fout("Output.txt");
    if (!fout) {
        std::cerr << "[rank 0] Ошибка: не удалось создать Output.txt\n";
        return;
    }

    fout << n << "\n";
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            fout << std::setprecision(15) << C[static_cast<size_t>(i) * n + j];
            if (j < n - 1) fout << " ";
        }
        fout << "\n";
    }
    fout << "Time: " << elapsed << " sec\n";
    fout << "Size: " << n << "x" << n
         << " (" << 3.0 * n * n * sizeof(double) / (1024.0 * 1024.0) << " MB)\n";
    fout << "Processes: " << numProcs << "\n";
    fout.close();
}

int main(int argc, char* argv[]) {

    MPI_Init(&argc, &argv);

    int rank, numProcs;
    MPI_Comm_rank(MPI_COMM_WORLD, &rank);   
    MPI_Comm_size(MPI_COMM_WORLD, &numProcs); 

    int    n       = 0;     
    double elapsed = 0.0;   

    std::vector<double> A_full, B_full, C_full;

    if (rank == 0) {
        int n_read = readMatrices(A_full, B_full);
        if (n_read < 0) {
            n = -1;  
        } else {
            n = n_read;
        }
    }

    MPI_Bcast(&n, 1, MPI_INT, 0, MPI_COMM_WORLD);

    if (n < 0) {
        if (rank == 0)
            std::cerr << "Завершение работы из-за ошибки чтения данных.\n";
        MPI_Finalize();
        return 1;
    }


    int baseRows  = n / numProcs;
    int remainder = n % numProcs;

    std::vector<int> rowsForProc(numProcs);  
    std::vector<int> sendCounts(numProcs);    
    std::vector<int> displs(numProcs);        

    int offset = 0;
    for (int r = 0; r < numProcs; r++) {
        rowsForProc[r] = baseRows + (r < remainder ? 1 : 0);
        sendCounts[r]  = rowsForProc[r] * n;   
        displs[r]      = offset;
        offset        += sendCounts[r];
    }

    int myRows = rowsForProc[rank];  

    std::vector<double> A_local(static_cast<size_t>(myRows) * n);

    MPI_Scatterv(
        A_full.data(),  
        sendCounts.data(),  
        displs.data(),      
        MPI_DOUBLE,         
        A_local.data(),     
        sendCounts[rank],   
        MPI_DOUBLE,         
        0,                  
        MPI_COMM_WORLD       
    );

    if (rank == 0) {
        A_full.clear();
        A_full.shrink_to_fit();
    }

    if (rank != 0) {
        B_full.resize(static_cast<size_t>(n) * n);
    }

    MPI_Bcast(
        B_full.data(),      
                             
        n * n,              
        MPI_DOUBLE,         
        0,                   
        MPI_COMM_WORLD       
    );


    std::vector<double> C_local(static_cast<size_t>(myRows) * n, 0.0);

    MPI_Barrier(MPI_COMM_WORLD);

    double t_start = MPI_Wtime();

    for (int i = 0; i < myRows; i++) {
        for (int k = 0; k < n; k++) {
            double a_ik = A_local[static_cast<size_t>(i) * n + k];
            for (int j = 0; j < n; j++) {
                C_local[static_cast<size_t>(i) * n + j] +=
                    a_ik * B_full[static_cast<size_t>(k) * n + j];
            }
        }
    }

    MPI_Barrier(MPI_COMM_WORLD);

    double t_end = MPI_Wtime();
    elapsed = t_end - t_start;


    if (rank == 0) {
        C_full.resize(static_cast<size_t>(n) * n);
    }

    MPI_Gatherv(
        C_local.data(),    
        sendCounts[rank],  
        MPI_DOUBLE,         
        C_full.data(),       
        sendCounts.data(), 
        displs.data(),     
        MPI_DOUBLE,      
        0,                 
        MPI_COMM_WORLD       
    );

    if (rank == 0) {
        writeResult(C_full, n, elapsed, numProcs);

        std::cout << std::fixed << std::setprecision(6);
        std::cout << "========================================\n";
        std::cout << "  MPI Matrix Multiplication — Complete\n";
        std::cout << "========================================\n";
        std::cout << "  Matrix size   : " << n << " x " << n << "\n";
        std::cout << "  Processes     : " << numProcs << "\n";
        std::cout << "  Elapsed time  : " << elapsed << " sec\n";
        std::cout << "  Memory (A+B+C): "
                  << 3.0 * n * n * sizeof(double) / (1024.0 * 1024.0)
                  << " MB\n";
        std::cout << "  Output file   : Output.txt\n";
        std::cout << "========================================\n";

        std::cout << "\n  Row distribution across processes:\n";
        for (int r = 0; r < numProcs; r++) {
            std::cout << "    rank " << std::setw(2) << r
                      << " : " << std::setw(5) << rowsForProc[r] << " rows"
                      << "  (rows " << std::setw(5) << displs[r] / n
                      << ".." << std::setw(5) << (displs[r] / n + rowsForProc[r] - 1)
                      << ")\n";
        }
        std::cout << std::endl;
    }

    MPI_Finalize();
    return 0;
}