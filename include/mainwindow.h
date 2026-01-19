#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QTableWidget>
#include <vector>
#include <string>

// Inclusions des Modèles et Métriques
#include "ResourceModel.h"
#include "MetricsCalculator.h"
#include "IAllocationStrategy.h" // Interface de base

// Inclusions des six stratégies d'allocation
#include "StaticAllocation.h"    // N'était pas inclus
#include "DynamicAllocation.h"
#include "MaxMinAllocation.h"
#include "PriorityAllocation.h"
#include "WeightedFairAllocation.h"
#include "DRFAllocation.h"

QT_BEGIN_NAMESPACE
namespace Ui { class MainWindow; }
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    // Constructeur et Destructeur
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private slots:
    // SLOTS PUBLICS (connectés aux actions utilisateur)

    // Configuration des tables
    void on_numResourcesSpinBox_valueChanged(int arg1);
    void on_numUsersSpinBox_valueChanged(int arg1);

    // Navigation
    void on_btnConfigToSelect_clicked();
    void on_btnSelectToConfig_clicked();
    void on_btnResultsToSelect_clicked();

    // Exécution
    void on_btnExecuteAllocation_clicked();

    // Méthode principale pour l'analyse comparative
    void runComparativeAnalysis();

private:
    // VARIABLES MEMBRES PRIVÉES

    // Pointeur vers l'UI générée par Qt Designer
    Ui::MainWindow *ui;

    // Données d'entrée stockées
    std::vector<Resource> resources;
    std::vector<User> users;
    int numResources = 1;
    int numUsers = 1;

    // FONCTIONS UTILITAIRES

    // Mise en place de l'UI
    void setupResourceTable(int count);
    void setupDemandTable(int numR, int numU);

    // Lecture des données depuis les QTableWidget
    void parseInputData();

    // Affichage des résultats (Obsolète mais gardé pour compatibilité ou détails futurs)
    void displayResults(const std::vector<User>& finalUsers,
                        const std::string& strategyName);
    
    // Affichage des résultats comparatifs
    struct StrategyResult {
        std::string name;
        double totalUtilization;
        double jainsFairness;
        std::vector<User> users; // Ajout des données complètes pour l'affichage détaillé
    };
    void displayComparativeResults(const std::vector<StrategyResult>& results);
};

#endif // MAINWINDOW_H
