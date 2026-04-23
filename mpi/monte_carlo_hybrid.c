#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <mpi.h>
#include <omp.h>
#include <time.h>

double rand_normal(unsigned int *seed) {
    double U1 = rand_r(seed) / (double)RAND_MAX;
    double U2 = rand_r(seed) / (double)RAND_MAX;
    return sqrt(-2.0 * log(U1)) * cos(2 * M_PI * U2);
}

int main(int argc, char *argv[]) {
    int rank, size;

    MPI_Init(&argc, &argv);
    MPI_Comm_rank(MPI_COMM_WORLD, &rank);
    MPI_Comm_size(MPI_COMM_WORLD, &size);

    int N = 1000000;
    int local_N = N / size;

    double S0 = 100.0, K = 100.0, r = 0.05, sigma = 0.2, T = 1.0;

    double local_sum = 0.0;

    double start = MPI_Wtime();

    #pragma omp parallel
    {
        unsigned int seed = time(NULL) + rank + omp_get_thread_num();

        #pragma omp for reduction(+:local_sum)
        for (int i = 0; i < local_N; i++) {
            double Z = rand_normal(&seed);

            double ST = S0 * exp((r - 0.5 * sigma * sigma) * T +
                                 sigma * sqrt(T) * Z);

            double payoff = fmax(ST - K, 0.0);
            local_sum += payoff;
        }
    }

    double global_sum;

    MPI_Reduce(&local_sum, &global_sum, 1, MPI_DOUBLE, MPI_SUM, 0, MPI_COMM_WORLD);

    double end = MPI_Wtime();

    if (rank == 0) {
        double price = exp(-r * T) * (global_sum / N);
        printf("Hybrid Price: %f\n", price);
        printf("Time Taken: %f seconds\n", end - start);
    }

    MPI_Finalize();
    return 0;
}
