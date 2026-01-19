#ifndef RESOURCEMODEL_H
#define RESOURCEMODEL_H

#include <vector>
#include <string>

// Structure pour stocker les informations de chaque ressource
struct Resource {
    std::string name;
    double capacity;
};

// Structure pour stocker les informations de chaque utilisateur
struct User {
    std::string name;
    double priority = 1.0; // Poids/Priorité par défaut

    // d_i_k : demande de l'utilisateur i pour la ressource k
    std::vector<double> demand;

    // x_i_k : allocation (résultat)
    std::vector<double> allocation;

    // Constructeur pour initialiser les vecteurs
    User(int numResources, const std::string& userName) : name(userName) {
        demand.resize(numResources, 0.0);
        allocation.resize(numResources, 0.0);
    }
};

#endif // RESOURCEMODEL_H
