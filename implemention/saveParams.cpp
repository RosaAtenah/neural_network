#include "../headers/saveParams.hpp"
#include <fstream>
#include <iostream>
#include <sstream>
#include "../headers/Matrice.hpp"
#include "../headers/Params.hpp"
#include <iomanip>

// Version simple et robuste de saveParams
// ============================================================================
// EXPLICATION DE saveParamsText
// ============================================================================

bool saveParams( Params params, const std::string& filename) {
    // 1. OUVERTURE DU FICHIER EN MODE TEXTE
    std::ofstream file(filename);  // Ouverture en mode texte (pas binaire)
    if (!file.is_open()) {
        std::cerr << "Erreur : impossible d'ouvrir " << filename << std::endl;
        return false;  // Échec si on ne peut pas ouvrir
    }

    try {  // 2. PROTECTION CONTRE LES ERREURS
        // 3. CONFIGURATION DE LA PRÉCISION
        file << std::fixed << std::setprecision(15);
        // std::fixed : notation décimale fixe (pas scientifique)
        // setprecision(15) : 15 chiffres après la virgule pour éviter la perte de précision
        
        // 4. ÉCRITURE DU NOMBRE DE COUCHES DE POIDS
        file << params.dW.size() << std::endl;
        // Exemple : si on a 3 couches -> écrit "3\n"
        
        // 5. ÉCRITURE DE CHAQUE MATRICE DE POIDS
        for (size_t i = 0; i < params.dW.size(); ++i) {
            int rows = params.dW[i].getLigne();    // nombre de lignes
            int cols = params.dW[i].getColonne();  // nombre de colonnes
            
            // 5a. ÉCRITURE DES DIMENSIONS DE LA MATRICE
            file << rows << " " << cols << std::endl;
            // Exemple : pour une matrice 256x784 -> écrit "256 784\n"
            
            // 5b. ÉCRITURE DES VALEURS DE LA MATRICE
            for (int r = 0; r < rows; ++r) {           // Pour chaque ligne
                for (int c = 0; c < cols; ++c) {       // Pour chaque colonne
                    file << params.dW[i].getValeur(r, c);  // Écrit la valeur
                    if (c < cols - 1) file << " ";     // Espace entre valeurs (pas à la fin)
                }
                file << std::endl;  // Nouvelle ligne après chaque ligne de la matrice
            }
        }
        
        // 6. ÉCRITURE DU NOMBRE DE BIAIS
        file << params.db.size() << std::endl;
        
        // 7. ÉCRITURE DE CHAQUE VECTEUR DE BIAIS
        for (size_t i = 0; i < params.db.size(); ++i) {
            int rows = params.db[i].getLigne();
            int cols = params.db[i].getColonne();
            
            // 7a. DIMENSIONS DU BIAIS
            file << rows << " " << cols << std::endl;
            // Exemple : pour un biais 256x1 -> écrit "256 1\n"
            
            // 7b. VALEURS DU BIAIS
            for (int r = 0; r < rows; ++r) {
                for (int c = 0; c < cols; ++c) {
                    file << params.db[i].getValeur(r, c);
                    if (c < cols - 1) file << " ";
                }
                file << std::endl;
            }
        }
        
        file.close();
        std::cout << "Paramètres sauvegardés (texte) dans " << filename << std::endl;
        return true;  // Succès
        
    } catch (const std::exception& e) {  // 8. GESTION D'ERREURS
        std::cerr << "Erreur lors de la sauvegarde texte : " << e.what() << std::endl;
        file.close();
        return false;  // Échec
    }
}

// ============================================================================
// EXEMPLE DE FICHIER GÉNÉRÉ pour un réseau {4, 3, 2}
// ============================================================================
/*
2                    <- Nombre de couches de poids (4->3 et 3->2)
3 4                  <- Dimensions W[0] : 3 lignes, 4 colonnes
0.123456789012345 -0.234567890123456 0.345678901234567 -0.456789012345678
0.567890123456789 -0.678901234567890 0.789012345678901 -0.890123456789012
0.901234567890123 -0.012345678901234 0.123456789012345 -0.234567890123456
2 3                  <- Dimensions W[1] : 2 lignes, 3 colonnes  
0.345678901234567 -0.456789012345678 0.567890123456789
-0.678901234567890 0.789012345678901 -0.890123456789012
2                    <- Nombre de biais
3 1                  <- Dimensions b[0] : 3 lignes, 1 colonne
0.111111111111111
-0.222222222222222
0.333333333333333
2 1                  <- Dimensions b[1] : 2 lignes, 1 colonne
-0.444444444444444
0.555555555555555
*/

// ============================================================================
// EXPLICATION DE getParamsText
// ============================================================================

Params getParams(const std::string& filename) {
    Params params;  // 1. STRUCTURE VIDE À REMPLIR
    std::ifstream file(filename);  // 2. OUVERTURE EN LECTURE
    
    if (!file.is_open()) {
        std::cerr << "Erreur : impossible d'ouvrir " << filename << std::endl;
        return params;  // Retourne structure vide si échec
    }

    try {
        // 3. LECTURE DU NOMBRE DE COUCHES DE POIDS
        size_t numLayers;
        file >> numLayers;  // Lit le premier nombre du fichier
        
        // 4. VÉRIFICATION DE SÉCURITÉ
        if (file.fail() || numLayers > 100) {  // Protection contre valeurs aberrantes
            std::cerr << "Erreur : nombre de couches invalide" << std::endl;
            file.close();
            return params;
        }
        
        // 5. RÉSERVATION DE MÉMOIRE (optimisation)
        params.dW.reserve(numLayers);  // Évite les réallocations multiples
        
        // 6. LECTURE DE CHAQUE MATRICE DE POIDS
        for (size_t i = 0; i < numLayers; ++i) {
            int rows, cols;
            file >> rows >> cols;  // Lit les dimensions
            
            // 6a. VÉRIFICATIONS DE SÉCURITÉ
            if (file.fail() || rows <= 0 || cols <= 0 || rows > 10000 || cols > 10000) {
                std::cerr << "Erreur : dimensions invalides" << std::endl;
                file.close();
                return params;
            }
            
            // 6b. CRÉATION DE LA MATRICE
            Matrice matrix(rows, cols);  // Constructeur avec dimensions
            
            // 6c. LECTURE DES VALEURS
            for (int r = 0; r < rows; ++r) {
                for (int c = 0; c < cols; ++c) {
                    double value;
                    file >> value;  // Lit une valeur double
                    
                    if (file.fail()) {  // Vérification après chaque lecture
                        std::cerr << "Erreur lecture données" << std::endl;
                        file.close();
                        return params;
                    }
                    
                    matrix.setValeur(r, c, value);  // Place la valeur dans la matrice
                }
            }
            
            params.dW.push_back(matrix);  // Ajoute la matrice au vecteur
        }
        
        // 7. MÊME PROCESSUS POUR LES BIAIS
        size_t numBias;
        file >> numBias;
        
        if (file.fail() || numBias > 100) {
            std::cerr << "Erreur : nombre de biais invalide" << std::endl;
            file.close();
            return params;
        }
        
        params.db.reserve(numBias);
        
        for (size_t i = 0; i < numBias; ++i) {
            int rows, cols;
            file >> rows >> cols;
            
            if (file.fail() || rows <= 0 || cols <= 0) {
                std::cerr << "Erreur : dimensions biais invalides" << std::endl;
                file.close();
                return params;
            }
            
            Matrice matrix(rows, cols);
            
            for (int r = 0; r < rows; ++r) {
                for (int c = 0; c < cols; ++c) {
                    double value;
                    file >> value;
                    
                    if (file.fail()) {
                        std::cerr << "Erreur lecture biais" << std::endl;
                        file.close();
                        return params;
                    }
                    
                    matrix.setValeur(r, c, value);
                }
            }
            
            params.db.push_back(matrix);
        }
        
        file.close();
        std::cout << "Paramètres chargés (texte) depuis " << filename << std::endl;
        return params;  // Retourne la structure complète
        
    } catch (const std::exception& e) {
        std::cerr << "Erreur lors du chargement texte : " << e.what() << std::endl;
        file.close();
        return params;  // Structure vide en cas d'erreur
    }
}

// ============================================================================
// AVANTAGES ET INCONVÉNIENTS
// ============================================================================
/*
AVANTAGES du format texte :
✓ Lisible par un humain
✓ Facile à déboguer
✓ Peut être édité manuellement
✓ Compatible entre différentes architectures
✓ Peut être lu par d'autres langages

INCONVÉNIENTS du format texte :
✗ Plus lent (conversion string ↔ double)
✗ Plus gros (15 caractères par nombre vs 8 bytes)
✗ Perte de précision possible (bien que minimisée avec setprecision(15))

QUAND UTILISER :
- Format texte : Debug, petits modèles, partage
- Format binaire : Production, gros modèles, vitesse
*/
