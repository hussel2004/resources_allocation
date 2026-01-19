#include "MaxMinAllocation.h"
#include <algorithm>
#include <cmath>
#include <map>

void MaxMinAllocation::allocate(std::vector<User>& users,
                                const std::vector<Resource>& resources) {
    if (users.empty() || resources.empty()) return;

    for (size_t k = 0; k < resources.size(); ++k) {
        double remainingCapacity = resources[k].capacity;

        // Utilisation d'une structure temporaire pour les utilisateurs actifs (indice, demande)
        // La map permet de trier par demande (clé)
        std::map<double, std::vector<size_t>> activeUsersByDemand;

        for (size_t i = 0; i < users.size(); ++i) {
            users[i].allocation[k] = 0.0; // Réinitialiser
            if (users[i].demand[k] > 0.0) {
                activeUsersByDemand[users[i].demand[k]].push_back(i);
            }
        }

        size_t activeCount = users.size();

        // Algorithme itératif Max-Min
        for (auto it = activeUsersByDemand.begin(); it != activeUsersByDemand.end(); ) {

            if (activeCount == 0) break;

            double currentDemandLevel = it->first;

            // Nombre d'utilisateurs avec une demande <= currentDemandLevel
            size_t satisfiedInPreviousSteps = 0;
            for (auto prev_it = activeUsersByDemand.begin(); prev_it != it; ++prev_it) {
                satisfiedInPreviousSteps += prev_it->second.size();
            }

            size_t remainingActive = activeCount - satisfiedInPreviousSteps;

            if (remainingActive == 0) break; // Devrait être impossible ici

            // Calcul du niveau d'allocation 'f' pour les utilisateurs non encore satisfaits
            // Ce niveau est calculé par rapport à la capacité restante et le nombre d'utilisateurs restants
            double currentFairShare = remainingCapacity / remainingActive;

            // La demande des utilisateurs dans ce bucket
            double allocationCeiling = currentDemandLevel;

            // L'allocation à donner à chaque utilisateur de ce bucket
            double finalAllocationLevel;

            if (currentFairShare <= allocationCeiling) {
                // La capacité restante est la contrainte: allouer la part égale à tous les restants.
                finalAllocationLevel = currentFairShare;

                // Allouer la part restante à tous les utilisateurs non encore satisfaits
                for(auto current_it = it; current_it != activeUsersByDemand.end(); ++current_it) {
                    for(size_t i : current_it->second) {
                        users[i].allocation[k] = currentFairShare;
                    }
                }
                remainingCapacity = 0.0;
                break; // Allocation terminée
            } else {
                // La demande est la contrainte: allouer la demande complète (currentDemandLevel)
                finalAllocationLevel = allocationCeiling;

                // Allouer la demande complète aux utilisateurs de ce bucket (ceux qui étaient 'it')
                for(size_t i : it->second) {
                    users[i].allocation[k] = finalAllocationLevel;
                    remainingCapacity -= finalAllocationLevel;
                }

                // Mettre à jour le nombre d'utilisateurs non satisfaits
                activeCount -= it->second.size();

                ++it; // Passer au bucket de demande suivant
            }
        }
    }
}
