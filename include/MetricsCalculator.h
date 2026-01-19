#ifndef METRICS_CALCULATOR_H
#define METRICS_CALCULATOR_H

#include "ResourceModel.h"
#include <vector>
#include <cmath>
#include <numeric>

class MetricsCalculator {
public:
    // Calcule l'utilisation totale (somme de toutes les allocations)
    double calculateTotalUtilization(const std::vector<User>& users);

    // Calcule l'indice de Jain (sur l'allocation totale par utilisateur)
    double calculateJainsFairness(const std::vector<User>& users);
};

#endif // METRICS_CALCULATOR_H
