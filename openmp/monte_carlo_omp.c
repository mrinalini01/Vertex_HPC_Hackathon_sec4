#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>
#include <omp.h>

// Thread-safe normal random generator
double rand_normal(unsigned int *seed) {
    double U1 = rand_r(seed) / (double)RAND_MAX;
    double U2 = rand_r(seed) / (double)RAND_MAX;
    return sqrt(-2.0 * log(U1)) * cos(2 * M_PI * U2);
}

int main() {
    int N = 1000000;

    double S0 = 100.0;
    double K = 100.0;
    double r = 0.05;
    double sigma = 0.2;
    double T = 1.0;

    double sum_payoff = 0.0;

    double start = omp_get_wtime();

    #pragma omp parallel
    {
        unsigned int seed = time(NULL) + omp_get_thread_num();

        #pragma omp for reduction(+:sum_payoff)
        for (int i = 0; i < N; i++) {
            double Z = rand_normal(&seed);

            double ST = S0 * exp((r - 0.5 * sigma * sigma) * T +
                                 sigma * sqrt(T) * Z);

            double payoff = fmax(ST - K, 0.0);
            sum_payoff += payoff;
        }
    }

    double price = exp(-r * T) * (sum_payoff / N);

    double end = omp_get_wtime();

    printf("Option Price: %f\n", price);
    printf("Time Taken: %f seconds\n", end - start);

    return 0;
}
