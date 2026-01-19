#include "StaticAllocation.h"
#include <algorithm> // Pour std::min

void StaticAllocation::allocate(std::vector<User>& users,
                                const std::vector<Resource>& resources) {
    if (users.empty() || resources.empty()) return;

    size_t numUsers = users.size();
    size_t numResources = resources.size();

    for (size_t k = 0; k < numResources; ++k) {
        double Bk = resources[k].capacity;

        // Division égale de la capacité pour la stratégie statique
        double equalShare = Bk / numUsers;

        for (size_t i = 0; i < numUsers; ++i) {
            // Dans le modèle statique pur, on alloue la part égale,
            // mais on ne dépasse JAMAIS la demande réelle (même si elle est plus petite).
            double demand_i_k = users[i].demand[k];
            users[i].allocation[k] = std::min(equalShare, demand_i_k);
        }
    }
}
