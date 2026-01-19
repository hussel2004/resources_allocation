#include "DRFAllocation.h"
#include <algorithm>
#include <cmath>
#include <vector>
#include <numeric>

// Structure pour suivre l'état de l'utilisateur dans l'algorithme DRF
struct DRFState {
    size_t userId;
    double currentDominantShare = 0.0;
    bool satisfied = false;
};

void DRFAllocation::allocate(std::vector<User>& users,
                             const std::vector<Resource>& resources) {
    if (users.empty() || resources.empty()) return;

    size_t numUsers = users.size();
    size_t numResources = resources.size();

    // 1. Initialisation
    std::vector<DRFState> states(numUsers);
    for (size_t i = 0; i < numUsers; ++i) {
        states[i].userId = i;
        // Initialiser l'allocation à zéro
        std::fill(users[i].allocation.begin(), users[i].allocation.end(), 0.0);
    }

    std::vector<double> remainingCapacity(numResources);
    for(size_t k = 0; k < numResources; ++k) {
        remainingCapacity[k] = resources[k].capacity;
    }

    // 2. Boucle d'allocation DRF
    while (true) {

        // a) Trouver l'utilisateur i* avec le share dominant minimum parmi les non-satisfaits
        auto minStateIt = std::min_element(states.begin(), states.end(),
                                           [](const DRFState& a, const DRFState& b) {
                                               if (a.satisfied != b.satisfied) return b.satisfied; // Les non-satisfaits sont "plus petits"
                                               return a.currentDominantShare < b.currentDominantShare;
                                           });

        if (minStateIt == states.end() || minStateIt->satisfied) {
            break; // Tous les utilisateurs sont satisfaits ou impossible à allouer
        }

        DRFState& minState = *minStateIt;
        User& user_i = users[minState.userId];

        // b) Calculer la part de demande que l'utilisateur i* peut recevoir (par rapport au reste)
        double maxFraction = 1.0;

        // Trouver la ressource R_k qui sera dominante si l'utilisateur reçoit sa demande
        size_t dominantResourceIndex = 0;

        for (size_t k = 0; k < numResources; ++k) {
            if (user_i.demand[k] > 0) {
                // Fraction que représente la demande pour la capacité totale restante
                double neededFraction = user_i.demand[k] / resources[k].capacity;

                // Déterminer l'index dominant (celui qui a le plus grand besoin fractionnel)
                if (neededFraction > user_i.demand[dominantResourceIndex] / resources[dominantResourceIndex].capacity) {
                    dominantResourceIndex = k;
                }

                // maxFraction est la fraction maximum du *besoin* que nous pouvons accorder
                // basée sur les capacités restantes
                maxFraction = std::min(maxFraction, remainingCapacity[k] / user_i.demand[k]);
            }
        }

        // c) Appliquer l'allocation (au minimum de 1.0 ou de la fraction maximale restante)
        if (maxFraction <= 0.0) {
            minState.satisfied = true; // Ne peut rien recevoir
            continue;
        }

        // L'allocation s'effectue sur le *besoin* (la demande d'utilisateur)
        double allocationFraction = std::min(1.0, maxFraction);

        // d) Allouer et mettre à jour les capacités/parts
        for (size_t k = 0; k < numResources; ++k) {
            double allocated_k = user_i.demand[k] * allocationFraction;

            user_i.allocation[k] += allocated_k;
            remainingCapacity[k] -= allocated_k;
        }

        // e) Mettre à jour le dominant share de l'utilisateur i*
        minState.currentDominantShare = 0.0;
        for (size_t k = 0; k < numResources; ++k) {
            // share = allocation / capacité totale
            double share = user_i.allocation[k] / resources[k].capacity;
            minState.currentDominantShare = std::max(minState.currentDominantShare, share);
        }

        // Si l'utilisateur a reçu 100% de sa demande, il est satisfait
        if (allocationFraction == 1.0) {
            minState.satisfied = true;
        }

        // Une fois qu'un utilisateur reçoit une allocation, sa dominant share augmente,
        // ce qui le rend moins prioritaire pour le prochain tour.
    }
}
