#include "PriorityAllocation.h"
#include <algorithm>
#include <cmath>

void PriorityAllocation::allocate(std::vector<User>& users,
                                  const std::vector<Resource>& resources) {
    if (users.empty() || resources.empty()) return;

    size_t numResources = resources.size();

    // 1. Trier les utilisateurs par priorité (décroissante)
    // Nous allons trier des indices (ou pointeurs) pour ne pas déplacer les objets User
    std::vector<User*> sortedUsers;
    for (auto& u : users) {
        sortedUsers.push_back(&u);
    }

    std::sort(sortedUsers.begin(), sortedUsers.end(),
              [](User* a, User* b) {
                  return a->priority > b->priority; // Tri par priorité décroissante
              });

    // 2. Allocation gloutonne par ressource
    for (size_t k = 0; k < numResources; ++k) {
        double remainingCapacity = resources[k].capacity;

        for (User* user : sortedUsers) {
            double demand_i_k = user->demand[k];

            if (remainingCapacity > 0.0 && demand_i_k > 0.0) {
                // Allocation = min(demande, capacité restante)
                double allocated = std::min(demand_i_k, remainingCapacity);

                user->allocation[k] = allocated;
                remainingCapacity -= allocated;
            } else {
                user->allocation[k] = 0.0;
            }
        }
    }
}
