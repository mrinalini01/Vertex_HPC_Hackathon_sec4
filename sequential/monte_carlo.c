#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

// Generate standard normal random number using Box-Muller
double rand_normal() {
    double U1 = (rand() + 1.0) / (RAND_MAX + 1.0);
    double U2 = (rand() + 1.0) / (RAND_MAX + 1.0);
    return sqrt(-2.0 * log(U1)) * cos(2 * M_PI * U2);
}

int main() {
    int N = 1000000;  // number of simulations

    // Option parameters
    double S0 = 100.0;   // initial stock price
    double K = 100.0;    // strike price
    double r = 0.05;     // risk-free rate
    double sigma = 0.2;  // volatility
    double T = 1.0;      // time to maturity

    double sum_payoff = 0.0;

    srand(time(NULL));  // seed random generator

    clock_t start = clock();

    for (int i = 0; i < N; i++) {
        double Z = rand_normal();

        double ST = S0 * exp((r - 0.5 * sigma * sigma) * T +
                             sigma * sqrt(T) * Z);

        double payoff = fmax(ST - K, 0.0);
        sum_payoff += payoff;
    }

    double price = exp(-r * T) * (sum_payoff / N);

    clock_t end = clock();
    double time_taken = (double)(end - start) / CLOCKS_PER_SEC;

    printf("Option Price: %f\n", price);
    printf("Time Taken: %f seconds\n", time_taken);

    return 0;
}
