#include "../headers/NeuralNetwork.hpp"
#include "../headers/ImageLoader.hpp"
#include "../headers/saveParams.hpp"

#include <iostream>
#include <fstream>

int main(int argc, char* argv[]) {
    if (argc != 3) {
        std::cout << "Usage: ./main <image.jpg> <model.bin>" << std::endl;
        return 1;
    }
    
    std::string imageFile = argv[1];
    std::string modelFile = argv[2];
    
    try {
        std::cout << "Chargement: " << imageFile << std::endl;
        ImageLoader img;
        if (!img.load(imageFile)) {
            std::cerr << "Erreur chargement image: " << imageFile << "\n";
            return 1;
        }
        
        std::cout << "Initialisation du réseau..." << std::endl;
        NeuralNetwork nn;
        std::vector<int> n = {
        784,    // input
        256,    // première couche cachée
        128,    // deuxième couche cachée (optionnel)
        62      // output
        };
        nn.setN(n);
        
        std::cout << "Chargement modèle: " << modelFile << std::endl;
        Params params = getParams("model.bin");

        if (params.dW.empty() && params.db.empty()) {
                std::cout << "Le fichier est vide ou les paramètres n'ont pas été trouvés." << std::endl;
                nn.configLayer();

        }
        else {
        bool dimensionsOK = true;
        
        if (params.dW.size() != n.size() - 1 || params.db.size() != n.size() - 1) {
            std::cout << "Avertissement: Nombre de couches incompatible." << std::endl;
            dimensionsOK = false;
        } else {
            for (size_t i = 0; i < params.dW.size(); ++i) {
                int expectedRows = n[i + 1];
                int expectedCols = n[i];
                
                if (params.dW[i].getLigne() != expectedRows || 
                    params.dW[i].getColonne() != expectedCols ||
                    params.db[i].getLigne() != expectedRows ||
                    params.db[i].getColonne() != 1) {
                    
                    std::cout << "Avertissement: Dimensions incompatibles pour la couche " << i << std::endl;
                    std::cout << "Attendu W: (" << expectedRows << "x" << expectedCols << "), ";
                    std::cout << "Trouvé W: (" << params.dW[i].getLigne() << "x" << params.dW[i].getColonne() << ")" << std::endl;
                    dimensionsOK = false;
                    break;
                }
            }
        }
        
        if (dimensionsOK) {
            std::cout << "Chargement des paramètres du modèle existant..." << std::endl;
            nn.setWeight(params.dW);
            nn.setBias(params.db);
            nn.configMoyenneCarre();

        } else {
            std::cout << "Initialisation de nouveaux paramètres (dimensions incompatibles)..." << std::endl;
            nn.configLayer();
        }
    }
        
        std::cout << "Traitement image..." << std::endl;
        std::vector<uint8_t> gray = img.resizeGray(28, 28);
        
        Matrice X(784, 1);
        for (int i = 0; i < 784; i++) {
            X.setValeur(i, 0, gray[i] / 255.0);
        }
        
        std::cout << "Prédiction..." << std::endl;
        int classIdx = nn.predict(X);

        std::cout << "classe : " << classIdx << std::endl;
        
        char result = '?';
        if (classIdx >= 0 && classIdx < 62) {
            if (classIdx < 10) {
                result = '0' + classIdx;
            } else if (classIdx < 36) {
                result = 'A' + (classIdx - 10);
            } else {
                result = 'a' + (classIdx - 36);
            }
        }
        
        std::cout << "\nRÉSULTAT: '" << result << "'" << std::endl;
        std::cout << "   (Classe: " << classIdx << ")" << std::endl;
        
        std::ofstream out("prediction.txt");
        out << "Caractère prédit: '" << result << "'\n";
        out << "Classe EMNIST: " << classIdx << "\n";
        out << "Image source: " << imageFile << "\n";
        out.close();
        
        std::cout << "Sauvé dans: prediction.txt" << std::endl;
        
    } catch (const std::exception& e) {
        std::cerr << "Erreur: " << e.what() << std::endl;
        return 1;
    }
    
    return 0;
}

