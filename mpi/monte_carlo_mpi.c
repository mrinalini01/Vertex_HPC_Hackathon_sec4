#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <mpi.h>
#include <time.h>

// Thread-safe normal random generator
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

    double S0 = 100.0;
    double K = 100.0;
    double r = 0.05;
    double sigma = 0.2;
    double T = 1.0;
    double local_sum = 0.0;
    double sum_sq = 0.0;   
    unsigned int seed = time(NULL) + rank;

    double start = MPI_Wtime();

    for (int i = 0; i < local_N; i++) {
        double Z = rand_normal(&seed);

        double ST = S0 * exp((r - 0.5 * sigma * sigma) * T +
                             sigma * sqrt(T) * Z);

        double payoff = fmax(ST - K, 0.0);
        local_sum += payoff;
	sum_sq += payoff * payoff;
    }

    double global_sum;
    MPI_Reduce(&local_sum, &global_sum, 1, MPI_DOUBLE, MPI_SUM, 0, MPI_COMM_WORLD);

    double global_sq;
    MPI_Reduce(&sum_sq, &global_sq, 1, MPI_DOUBLE, MPI_SUM, 0, MPI_COMM_WORLD);

    double end = MPI_Wtime();

    if (rank == 0) {
        double price = exp(-r * T) * (global_sum / N);
        double mean = global_sum / N;
        double variance = (global_sq / N) - (mean * mean);
        double stddev = sqrt(variance);
        double ci_low = mean - 1.96 * stddev / sqrt(N);
        double ci_high = mean + 1.96 * stddev / sqrt(N);
        printf("Confidence Interval: [%f, %f]\n", ci_low, ci_high);
        printf("Option Price: %f\n", price);
        printf("Time Taken: %f seconds\n", end - start);
    }

    MPI_Finalize();
    return 0;
}
