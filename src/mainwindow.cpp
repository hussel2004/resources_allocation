#include "mainwindow.h"
#include "ui_mainwindow.h"
#include <QMessageBox>
#include <QTableWidgetItem>
#include <QStringList>
#include <QDebug>
#include <algorithm> // Pour std::min, std::max
#include <cmath>     // Pour std::round

// Inclusions de toutes les stratégies et utilitaires
#include "StaticAllocation.h"
#include "DynamicAllocation.h"
#include "MaxMinAllocation.h"
#include "PriorityAllocation.h"
#include "WeightedFairAllocation.h"
#include "DRFAllocation.h" // Ajout de DRF

// ====================================================================
// CONSTRUCTEUR & DESTRUCTEUR
// ====================================================================

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);

    // Initialise les tables au démarrage (avec les valeurs par défaut)
    setupResourceTable(numResources); // numResources = 1 par défaut
    setupDemandTable(numResources, numUsers); // numUsers = 1 par défaut

    // Configuration des SpinBoxes pour plus de clarté
    ui->numUsersSpinBox->setPrefix("Number of Users: ");
    ui->numUsersSpinBox->setMinimum(1);
    
    ui->numResourcesSpinBox->setPrefix("Number of Resources: ");
    ui->numResourcesSpinBox->setMinimum(1);

    // Définit la page de configuration comme page de départ (Index 0)
    // NOTE: Assurez-vous que l'objet dans Qt Designer s'appelle bien 'stackedWidget'.
    ui->stackedWidget->setCurrentIndex(0);
}

MainWindow::~MainWindow()
{
    delete ui;
}

// ====================================================================
// FONCTIONS UTILITAIRES (Mise en place de l'UI)
// ====================================================================

void MainWindow::setupResourceTable(int count) {
    ui->tableResources->setRowCount(count);
    ui->tableResources->setColumnCount(2); // Modifié à 2 colonnes
    ui->tableResources->setHorizontalHeaderLabels({"Capacité (B_k)", "Libellé"}); // En-têtes mis à jour

    for (int k = 0; k < count; ++k) {
        // Colonne 0 : Capacité
        ui->tableResources->setVerticalHeaderItem(k, new QTableWidgetItem(QString::number(k + 1))); // Utilisation simple d'un numéro pour la ligne

        // Rétention des données existantes ou ajout d'une valeur par défaut pour la capacité
        if (!ui->tableResources->item(k, 0)) {
            ui->tableResources->setItem(k, 0, new QTableWidgetItem("100"));
        }

        // Colonne 1 : Libellé
        if (!ui->tableResources->item(k, 1)) {
             // Nom par défaut : R1, R2, etc.
            ui->tableResources->setItem(k, 1, new QTableWidgetItem(QString("R%1").arg(k + 1)));
        }
    }
    ui->tableResources->resizeColumnsToContents();
}

void MainWindow::setupDemandTable(int numR, int numU) {
    ui->tableDemand->setRowCount(numU);
    ui->tableDemand->setColumnCount(numR + 1); // +1 pour la colonne Priorité

    QStringList headers = {"Priorité (w_i)"};
    for(int k = 0; k < numR; ++k) {
        headers << QString("Demande R%1 (d_i,%1)").arg(k + 1);
    }
    ui->tableDemand->setHorizontalHeaderLabels(headers);

    for (int i = 0; i < numU; ++i) {
        ui->tableDemand->setVerticalHeaderItem(i, new QTableWidgetItem(QString("U%1").arg(i + 1)));
        for (int j = 0; j < numR + 1; ++j) {
            if (!ui->tableDemand->item(i, j)) {
                // Valeur par défaut : Priorité=1.0, Demande=10
                QString defaultValue = (j == 0) ? "1.0" : "10";
                ui->tableDemand->setItem(i, j, new QTableWidgetItem(defaultValue));
            }
        }
    }
    ui->tableDemand->resizeColumnsToContents();
}

// ====================================================================
// SLOTS (Page 1: Configuration)
// ====================================================================

void MainWindow::on_numResourcesSpinBox_valueChanged(int arg1) {
    numResources = arg1;
    setupResourceTable(arg1);
    setupDemandTable(arg1, numUsers);
}

void MainWindow::on_numUsersSpinBox_valueChanged(int arg1) {
    numUsers = arg1;
    setupDemandTable(numResources, arg1);
}

void MainWindow::parseInputData() {
    resources.clear();
    users.clear();

    // 1. Parsing des ressources (Capacités B_k)
    for (int k = 0; k < numResources; ++k) {
        Resource r;
        
        // Lecture de la capacité (Colonne 0)
        QTableWidgetItem* itemCap = ui->tableResources->item(k, 0);
        r.capacity = itemCap ? itemCap->text().toDouble() : 0.0;

        // Lecture du libellé (Colonne 1)
        QTableWidgetItem* itemLabel = ui->tableResources->item(k, 1);
        if (itemLabel && !itemLabel->text().isEmpty()) {
            r.name = itemLabel->text().toStdString();
        } else {
             // Fallback si vide
            r.name = QString("R%1").arg(k + 1).toStdString();
        }

        resources.push_back(r);
    }

    // 2. Parsing des utilisateurs (Demandes d_i_k et Priorités w_i)
    for (int i = 0; i < numUsers; ++i) {
        User u(numResources, QString("U%1").arg(i + 1).toStdString());

        // Priorité (colonne 0)
        QTableWidgetItem* itemPrio = ui->tableDemand->item(i, 0);
        u.priority = itemPrio ? itemPrio->text().toDouble() : 1.0;

        // Demandes (colonnes 1 à numResources)
        for (int k = 0; k < numResources; ++k) {
            QTableWidgetItem* itemDemand = ui->tableDemand->item(i, k + 1);
            u.demand[k] = itemDemand ? itemDemand->text().toDouble() : 0.0;
        }
        users.push_back(u);
    }
}

void MainWindow::on_btnConfigToSelect_clicked() {
    // Vérification simple pour éviter des cas extrêmes
    if (numUsers < 1 || numResources < 1) {
        QMessageBox::critical(this, "Erreur", "Veuillez définir au moins 1 utilisateur et 1 ressource.");
        return;
    }

    // 1. Lire et stocker les données d'entrée
    parseInputData();

    // 2. Lancer l'analyse comparative directement
    runComparativeAnalysis();
}

// ====================================================================
// SLOTS (Page 2: Sélection de Stratégie)
// ====================================================================

void MainWindow::on_btnSelectToConfig_clicked() {
    ui->stackedWidget->setCurrentIndex(0); // Retour à la configuration (Index 0)
}

void MainWindow::on_btnExecuteAllocation_clicked() {
    IAllocationStrategy* chosenStrategy = nullptr;
    std::string strategyName = "Non sélectionnée";

    // Instanciation de la stratégie basée sur le QRadioButton sélectionné
    if (ui->radioStatic->isChecked()) {
        chosenStrategy = new StaticAllocation();
    } else if (ui->radioDynamic->isChecked()) {
        chosenStrategy = new DynamicAllocation();
    } else if (ui->radioMaxMin->isChecked()) {
        chosenStrategy = new MaxMinAllocation();
    } else if (ui->radioPriority->isChecked()) {
        chosenStrategy = new PriorityAllocation();
    } else if (ui->radioWeightedFair->isChecked()) {
        chosenStrategy = new WeightedFairAllocation();
    } else if (ui->radioDRF->isChecked()) {
        chosenStrategy = new DRFAllocation();
    }

    if (chosenStrategy) {
        // Copie des utilisateurs pour que l'allocation modifie la copie
        std::vector<User> usersCopy = users;
        strategyName = chosenStrategy->getName();

        // Exécution de l'algorithme d'allocation
        chosenStrategy->allocate(usersCopy, resources);

        // Affichage des résultats
        displayResults(usersCopy, strategyName);

        delete chosenStrategy; // Nettoyage de la stratégie allouée

        // Passer à la fenêtre de résultats (Index 2)
        ui->stackedWidget->setCurrentIndex(2);
    } else {
        QMessageBox::warning(this, "Erreur", "Veuillez sélectionner une stratégie.");
    }
}

// ====================================================================
// SLOTS & FONCTIONS UTILITAIRES (Page 3: Résultats)
// ====================================================================

void MainWindow::displayResults(const std::vector<User>& finalUsers,
                                const std::string& strategyName) {
    // Afficher le nom de la stratégie (Assurez-vous d'avoir un QLabel nommé 'labelStrategyName')
    ui->labelStrategyName->setText(QString::fromStdString("Stratégie: " + strategyName));

    int numR = resources.size();
    int numU = finalUsers.size();

    // 1. Afficher la matrice d'allocation X
    ui->tableResults->setRowCount(numU);
    ui->tableResults->setColumnCount(numR);

    QStringList headers;
    for (const auto& r : resources) {
        headers << QString::fromStdString(r.name);
    }
    ui->tableResults->setHorizontalHeaderLabels(headers);

    for (int i = 0; i < numU; ++i) {
        ui->tableResults->setVerticalHeaderItem(i, new QTableWidgetItem(QString::fromStdString(finalUsers[i].name)));
        for (int k = 0; k < numR; ++k) {
            // Affichage avec 2 décimales de précision
            ui->tableResults->setItem(i, k, new QTableWidgetItem(QString::number(finalUsers[i].allocation[k], 'f', 2)));
        }
    }
    ui->tableResults->resizeColumnsToContents();

    // 2. Calculer et afficher les métriques
    MetricsCalculator calculator;
    double utilization = calculator.calculateTotalUtilization(finalUsers);
    double jain = calculator.calculateJainsFairness(finalUsers);

    // Assurez-vous d'avoir des QLineEdit nommés 'lineEditUtilization' et 'lineEditJain'
    ui->lineEditUtilization->setText(QString::number(utilization, 'f', 2));
    ui->lineEditJain->setText(QString::number(jain, 'f', 4));
}


void MainWindow::on_btnResultsToSelect_clicked() {
    ui->stackedWidget->setCurrentIndex(0); // Retour à la configuration (Index 0)
}

// ====================================================================
// NOUVELLE LOGIQUE: ANALYSE COMPARATIVE
// ====================================================================

void MainWindow::runComparativeAnalysis() {
    std::vector<StrategyResult> results;
    
    // Liste des stratégies à tester
    std::vector<IAllocationStrategy*> strategies;
    strategies.push_back(new StaticAllocation());
    strategies.push_back(new DynamicAllocation());
    strategies.push_back(new MaxMinAllocation());
    strategies.push_back(new PriorityAllocation());
    strategies.push_back(new WeightedFairAllocation());
    strategies.push_back(new DRFAllocation());

    MetricsCalculator calculator;

    for (auto strategy : strategies) {
        // Copie propre des utilisateurs pour chaque exécution
        std::vector<User> currentUsers = users;
        
        // Exécution
        strategy->allocate(currentUsers, resources);
        
        // Calcul des métriques
        double util = calculator.calculateTotalUtilization(currentUsers);
        double jain = calculator.calculateJainsFairness(currentUsers);
        
        // Stockage du résultat complet
        results.push_back({strategy->getName(), util, jain, currentUsers});
        
        delete strategy; // Nettoyage
    }

    // Affichage
    displayComparativeResults(results);
    
    // Navigation vers la page de résultats
    ui->stackedWidget->setCurrentIndex(2);
}

void MainWindow::displayComparativeResults(const std::vector<StrategyResult>& results) {
    // 1. Nettoyer proprement la page_3 (sauf le layout s'il existe déjà et qu'on veut le réutiliser, mais ici on repart de zéro)
    // On supprime les enfants existants pour reconstruire la grille
    qDeleteAll(ui->page_3->children());
    
    // 2. Créer le layout principal de la page
    QVBoxLayout* pageLayout = new QVBoxLayout(ui->page_3);
    pageLayout->setContentsMargins(5, 5, 5, 5); // Marges réduites
    
    // Titre
    QLabel* mainTitle = new QLabel("Comparaison des Stratégies (Vue Grille)", ui->page_3);
    mainTitle->setStyleSheet("font-size: 14pt; font-weight: bold; color: #3b8ed0;");
    mainTitle->setAlignment(Qt::AlignCenter);
    pageLayout->addWidget(mainTitle);

    // 3. Créer la grille 2x3
    QGridLayout* gridLayout = new QGridLayout();
    gridLayout->setSpacing(5); // Espacement réduit
    
    int row = 0;
    int col = 0;

    for (const auto& res : results) {
        // Groupe pour chaque stratégie
        QGroupBox* group = new QGroupBox(QString::fromStdString(res.name));
        group->setStyleSheet("QGroupBox { font-weight: bold; border: 1px solid #555; border-radius: 4px; margin-top: 5px; } "
                             "QGroupBox::title { subcontrol-origin: margin; left: 10px; padding: 0 3px; }");
        
        QVBoxLayout* groupLayout = new QVBoxLayout(group);
        groupLayout->setContentsMargins(2, 10, 2, 2);
        
        // Tableau d'allocation
        int numUsersLocal = res.users.size();
        int numResourcesLocal = resources.size();
        
        QTableWidget* table = new QTableWidget(numUsersLocal, numResourcesLocal);
        // Styles compacts
        table->setStyleSheet("QTableWidget { gridline-color: #444; font-size: 8pt; border: none; } "
                             "QHeaderView::section { font-size: 8pt; padding: 2px; }");
        table->verticalHeader()->setVisible(true); // Voir les U1, U2...
        table->verticalHeader()->setDefaultSectionSize(20); // Hauteur ligne réduite
        table->horizontalHeader()->setDefaultSectionSize(40); // Largeur colonne réduite
        table->setShowGrid(true);
        table->setEditTriggers(QAbstractItemView::NoEditTriggers); // Lecture seule
        table->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);
        
        // Remplissage headers
        QStringList hHeaders;
        for(const auto& r : resources) hHeaders << QString::fromStdString(r.name);
        table->setHorizontalHeaderLabels(hHeaders);
        
        QStringList vHeaders;
        for(const auto& u : res.users) vHeaders << QString::fromStdString(u.name);
        table->setVerticalHeaderLabels(vHeaders);

        // Remplissage données
        for(int i=0; i<numUsersLocal; ++i) {
            for(int j=0; j<numResourcesLocal; ++j) {
                QTableWidgetItem* item = new QTableWidgetItem(QString::number(res.users[i].allocation[j], 'f', 2));
                item->setTextAlignment(Qt::AlignCenter);
                table->setItem(i, j, item);
            }
        }
        
        groupLayout->addWidget(table);

        // Métriques (Utilisation et Jain) en bas du groupe
        QLabel* metricsLabel = new QLabel(QString("Utot: %1  |  Jain: %2")
                                          .arg(res.totalUtilization, 0, 'f', 2)
                                          .arg(res.jainsFairness, 0, 'f', 4));
        metricsLabel->setStyleSheet("font-size: 9pt; font-weight: bold; color: #ddd;");
        metricsLabel->setAlignment(Qt::AlignCenter);
        groupLayout->addWidget(metricsLabel);

        // Ajouter le groupe à la grille
        gridLayout->addWidget(group, row, col);
        
        // Gestion des indices 2x3
        col++;
        if (col > 2) {
            col = 0;
            row++;
        }
    }
    
    // Ajouter la grille au layout principal (la grille prend tout l'espace restant)
    pageLayout->addLayout(gridLayout, 1);

    // 4. Bouton de retour en bas
    QPushButton* btnReturn = new QPushButton("Retour à la Configuration", ui->page_3);
    btnReturn->setFixedHeight(30);
    btnReturn->setStyleSheet("font-size: 10pt;");
    connect(btnReturn, &QPushButton::clicked, this, &MainWindow::on_btnResultsToSelect_clicked);
    pageLayout->addWidget(btnReturn);
}
