#include "WeightedFairAllocation.h"
#include <numeric>
#include <algorithm>
#include <cmath>

void WeightedFairAllocation::allocate(std::vector<User>& users,
                                      const std::vector<Resource>& resources) {
    if (users.empty() || resources.empty()) return;

    size_t numUsers = users.size();
    size_t numResources = resources.size();

    // Calculer le poids total (somme des priorités)
    double totalWeight = 0.0;
    for (const auto& user : users) {
        totalWeight += user.priority;
    }

    if (totalWeight <= 0.0) {
        // Aucune priorité définie, réinitialisation de l'allocation
        for (auto& user : users) {
            std::fill(user.allocation.begin(), user.allocation.end(), 0.0);
        }
        return;
    }

    for (size_t k = 0; k < numResources; ++k) {
        double Bk = resources[k].capacity;
        double remainingCapacity = Bk;

        // Allocation basée sur la pondération
        for (size_t i = 0; i < numUsers; ++i) {
            double weight_i = users[i].priority;
            double demand_i_k = users[i].demand[k];

            // Part théorique proportionnelle au poids
            double proportionalShare = (weight_i / totalWeight) * Bk;

            // Allocation effective: min(part proportionnelle, demande)
            double allocated = std::min(proportionalShare, demand_i_k);

            users[i].allocation[k] = allocated;
            remainingCapacity -= allocated;
        }

        // --- Optionnel : Réallouer la capacité restante (si certains n'ont pas utilisé leur part) ---
        // Ce mécanisme est complexe à implémenter correctement et peut être omis
        // pour la version simple de Weighted Fair Allocation, qui se concentre sur
        // la distribution basée sur les poids initiaux.
        // Si vous voulez l'implémenter, il faudrait une boucle de réallocation itérative
        // similaire à Max-Min, mais pondérée.
    }
}
