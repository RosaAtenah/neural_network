#ifndef MATRICE_H
#define MATRICE_H

#include <vector>

class Matrice {
    private:
        int colonne;
        int ligne;
        std::vector<double> m;

    public:
        Matrice();

        Matrice(int l , int c);
        ~Matrice();
        Matrice sumColumn();
        Matrice operator+(const Matrice& other) ;
        Matrice operator*(const Matrice& other) ; //multiplication matriciel
        Matrice operator%(const Matrice& other) ; //mutltiplication membre à membre


        Matrice& operator*=(int n);
        Matrice& operator=(Matrice mat);


        Matrice transpose();
        Matrice sqrt();
        Matrice reciprocal();
        Matrice clamps(double eps);
        double dot(const Matrice& other); //produit scalaire 
        double linearSomme();
        Matrice operator+(double n);
        Matrice operator*(double n);
        Matrice operator/(double n);
        Matrice operator-(const Matrice& other) ;

        Matrice operator-();
        Matrice log();

        void setMatrice(std::vector<std::vector<double>> matrice);
        void setValeur(int l , int c , double valeur);
        double getValeur(int l , int c );
        void multiplicationMembrePartiel(const Matrice& B, Matrice& res, int debut, int fin);
        void setColonne(int c);
        void setLigne(int l);
        int getLigne();
        int getColonne();
        void print();
        static void multiplicationPartiel(const Matrice& A, const Matrice& B, Matrice& C, int debut, int fin);        void set_random(double limit);
    inline double& operator()(int i, int j) {
        return m[i * colonne + j];
    }        
};
#endif
