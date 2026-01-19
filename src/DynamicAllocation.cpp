#include "DynamicAllocation.h"
#include <numeric>
#include <algorithm>
#include <cmath>

void DynamicAllocation::allocate(std::vector<User>& users,
                                 const std::vector<Resource>& resources) {
    if (users.empty() || resources.empty()) return;

    size_t numUsers = users.size();
    size_t numResources = resources.size();

    for (size_t k = 0; k < numResources; ++k) {
        double Bk = resources[k].capacity;

        // Calculer la demande totale D_k pour la ressource k
        double totalDemand_k = 0.0;
        for (const auto& user : users) {
            totalDemand_k += user.demand[k];
        }

        if (totalDemand_k <= 0.0) {
            // Aucune demande, pas d'allocation
            for (size_t i = 0; i < numUsers; ++i) {
                users[i].allocation[k] = 0.0;
            }
            continue;
        }

        // Si la capacité B_k est suffisante, allouer la demande complète
        if (totalDemand_k <= Bk) {
            for (size_t i = 0; i < numUsers; ++i) {
                users[i].allocation[k] = users[i].demand[k];
            }
        } else {
            // Si D_k > B_k, allouer proportionnellement à la demande
            double remainingCapacity = Bk;

            // 1. Allocation proportionnelle initiale
            for (size_t i = 0; i < numUsers; ++i) {
                // Formule: (d_i,k / D_k) * B_k
                users[i].allocation[k] = (users[i].demand[k] / totalDemand_k) * Bk;
            }

            // Note: Dans cette stratégie, comme l'allocation initiale est
            // basée sur le ratio (d_i,k / D_k) * B_k et que B_k < D_k,
            // l'allocation x_i,k sera toujours inférieure à la demande d_i,k.
            // Donc le min(allocation_proportionnelle, demande) n'est pas nécessaire
            // à moins qu'on ne veuille réallouer le surplus (ce qui complexifierait
            // le modèle demand-based simple). On garde la proportion simple.
        }
    }
}
