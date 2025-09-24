
#include "../headers/NeuralNetwork.hpp"
#include "../headers/Matrice.hpp"
#include "../headers/Params.hpp"
#include <iostream>
#include <vector> 
#include <random>
#include "../headers/saveParams.hpp"



int main(){     
        NeuralNetwork neuralnetwork(2 , 1 , 2);
        Params resultat ;
        std::vector<int> n = {
        784,    // input
        256,    // première couche cachée
        128,    // deuxième couche cachée (optionnel)
        62      // output
        };
        neuralnetwork.setN(n);

        Params params = getParams("model.bin");

        if (params.dW.empty() && params.db.empty()) {
                std::cout << "Le fichier est vide ou les paramètres n'ont pas été trouvés." << std::endl;
                neuralnetwork.configLayer();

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
            neuralnetwork.setWeight(params.dW);
            neuralnetwork.setBias(params.db);
            neuralnetwork.configMoyenneCarre();

        } else {
            std::cout << "Initialisation de nouveaux paramètres (dimensions incompatibles)..." << std::endl;
            neuralnetwork.configLayer();
        }
    }

        
        neuralnetwork.loadDataset("./emnist-byclass-train-images-idx3-ubyte" , "./emnist-byclass-train-labels-idx1-ubyte");
        neuralnetwork.setBatchSize(128);
        neuralnetwork.setClasse(62);

        neuralnetwork.setSeuil(0.5);
        neuralnetwork.setLearningRate(0.01);
        resultat = neuralnetwork.train();
        // neuralnetwork.prediction(resultat);
        if( saveParams(resultat , "model.bin")){
                std::cout << "reussite d'archivage" << std::endl;
        }
        return 0;
}

