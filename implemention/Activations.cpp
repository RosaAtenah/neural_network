#include <cmath>
#include <algorithm>
#include "../headers/Matrice.hpp"
#include <iostream>


class Activations {
public:
    // Sigmoïde
    static Matrice sigmoid(Matrice Z) {
        Matrice res(Z.getLigne() , Z.getColonne());

        for(int i= 0 ; i<Z.getLigne() ; i++){
            for(int j=0 ; j<Z.getColonne() ; j++){
                double val = 1.0 / (1.0 + std::exp(-Z.getValeur(i,j)));
                res.setValeur(i,j,val);
            }
        }

        return res;
    }

    // Dérivée sigmoïde
    static Matrice sigmoid_derivative(Matrice Z) {
        Matrice s = sigmoid(Z);
        Matrice res(Z.getLigne() , Z.getColonne());

        for(int i= 0 ; i<Z.getLigne() ; i++){
            for(int j=0 ; j<Z.getColonne() ; j++){
                double val = s.getValeur(i,j) * (1 - s.getValeur(i,j));
                res.setValeur(i,j, val);
            }
        }

        return res;
    }

    // Tanh
    static Matrice tanh( Matrice Z) {

        Matrice res(Z.getLigne() , Z.getColonne());

        for(int i= 0 ; i<Z.getLigne() ; i++){
            for(int j=0 ; j<Z.getColonne() ; j++){
                double val = std::tanh(Z.getValeur(i,j));
                res.setValeur(i,j,val);
            }
        }

    
        return res;
    }

    // Dérivée tanh
    static Matrice tanh_derivative( Matrice Z) {
        Matrice s = tanh(Z);
        Matrice res(Z.getLigne() , Z.getColonne());

        for(int i= 0 ; i<Z.getLigne() ; i++){
            for(int j=0 ; j<Z.getColonne() ; j++){
                double val =(1 - s.getValeur(i,j) * s.getValeur(i,j));
                res.setValeur(i,j, val);
            }
        }

        return res;
    }

    // ReLU
    static Matrice ReLU( Matrice Z) {
        Matrice res(Z.getLigne() , Z.getColonne());

        for(int i= 0 ; i<Z.getLigne() ; i++){
            for(int j=0 ; j<Z.getColonne() ; j++){
                double val = std::max(0.0 , Z.getValeur(i,j));
                res.setValeur(i,j,val);
            }
        }

        return res;
       
    }

    // Dérivée ReLU
    static Matrice ReLU_derivative( Matrice Z) {
        Matrice res(Z.getLigne() , Z.getColonne());

        for(int i= 0 ; i<Z.getLigne() ; i++){
            for(int j=0 ; j<Z.getColonne() ; j++){
                double val = ( Z.getValeur(i,j) > 0 ? 1.0 : 0.0);
                res.setValeur(i,j,val);
            }
        }


        return res;
    }

    // Leaky ReLU
    static Matrice leaky_ReLU(Matrice Z, double alpha=0.01) {
        Matrice res(Z.getLigne() , Z.getColonne());

        for(int i= 0 ; i<Z.getLigne() ; i++){
            for(int j=0 ; j<Z.getColonne() ; j++){
                double val = Z.getValeur(i,j);
                val = (val > 0 ? val : alpha * val);
                res.setValeur(i,j,val);
            }
        }

        return res;
    }

    static Matrice leaky_ReLU_derivative( Matrice Z, double alpha=0.01) {
        Matrice res(Z.getLigne() , Z.getColonne());

        for(int i= 0 ; i<Z.getLigne() ; i++){
            for(int j=0 ; j<Z.getColonne() ; j++){
                double val = Z.getValeur(i,j);
                val = (val > 0 ? 1.0 : alpha);
                res.setValeur(i,j,val);
            }
        }

        return res;
    }

   static Matrice softmax(Matrice Z) {
    Matrice res(Z.getLigne(), Z.getColonne());
    
    // Pour chaque échantillon (colonne)
    for(int j = 0; j < Z.getColonne(); j++) {
        // 1. Trouver le maximum de la colonne j (stabilité numérique)
        double maxVal = -std::numeric_limits<double>::infinity();
        for(int i = 0; i < Z.getLigne(); i++) {
            if(Z.getValeur(i, j) > maxVal) {
                maxVal = Z.getValeur(i, j);
            }
        }
        
        // 2. Calculer la somme des exponentielles pour la colonne j
        double sumExp = 0.0;
        for(int i = 0; i < Z.getLigne(); i++) {
            sumExp += std::exp(Z.getValeur(i, j) - maxVal);
        }
        
        // 3. Appliquer softmax à chaque élément de la colonne j
        for(int i = 0; i < Z.getLigne(); i++) {
            double val = std::exp(Z.getValeur(i, j) - maxVal) / sumExp;
            res.setValeur(i, j, val);
        }
    }
    
    return res;
}
};


// for (int i = 0; i < Z.lignes(); i++) {
//             // Trouver le max de la ligne (stabilité numérique)
//             double maxVal = Z(i, 0);
//             for (int j = 1; j < Z.colonnes(); j++) {
//                 if (Z(i, j) > maxVal) maxVal = Z(i, j);
//             }

//             // Calcul des exponentielles
//             double sumExp = 0.0;
//             for (int j = 0; j < Z.colonnes(); j++) {
//                 A(i, j) = std::exp(Z(i, j) - maxVal); // stabilité numérique
//                 sumExp += A(i, j);
//             }

//             // Normalisation
//             for (int j = 0; j < Z.colonnes(); j++) {
//                 A(i, j) /= sumExp;
//             }
//         }
//         return A;