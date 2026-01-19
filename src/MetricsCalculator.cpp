#include "MetricsCalculator.h"

double MetricsCalculator::calculateTotalUtilization(const std::vector<User>& users) {
    if (users.empty()) return 0.0;

    double totalUtilization = 0.0;

    // Itère sur chaque utilisateur et chaque ressource pour sommer les allocations
    for (const auto& user : users) {
        for (double x_i_k : user.allocation) {
            totalUtilization += x_i_k;
        }
    }
    return totalUtilization;
}

double MetricsCalculator::calculateJainsFairness(const std::vector<User>& users) {
    if (users.empty()) return 0.0;

    int n = users.size();

    // Calcul de l'allocation totale reçue par chaque utilisateur (x_i)
    std::vector<double> totalAllocationPerUser(n, 0.0);
    for (int i = 0; i < n; ++i) {
        totalAllocationPerUser[i] = std::accumulate(users[i].allocation.begin(),
                                                    users[i].allocation.end(), 0.0);
    }

    double sum_xi = 0.0;
    double sum_xi_squared = 0.0;

    for (double xi : totalAllocationPerUser) {
        sum_xi += xi;
        sum_xi_squared += (xi * xi);
    }

    if (sum_xi_squared == 0.0 || n == 0) {
        return 0.0;
    }

    // Formule de l'indice de Jain: (sum(xi))^2 / (n * sum(xi^2))
    return (sum_xi * sum_xi) / (n * sum_xi_squared);
}
