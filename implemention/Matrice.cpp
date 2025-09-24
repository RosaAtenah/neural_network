#include "../headers/Matrice.hpp"
#include <vector>
#include <iostream>
#include <cmath>
#include <random>
#include <thread>

Matrice::Matrice(int l , int c){
    ligne = l;
    colonne = c;
    m.resize(ligne * colonne);   
}


Matrice::Matrice(){
    ligne = 0;
    colonne = 0;
    m.resize(ligne * colonne , 0.0);   
}


Matrice::~Matrice(){
}


Matrice Matrice::sumColumn() {
    Matrice resultat(ligne, 1);
    int base = 0;
    for (int i = 0; i < ligne; i++) {
        double s = 0.0;
        base = i * colonne;
        for (int j = 0; j < colonne; j++) {
            s += m[base + j];
        }
        resultat(i, 0) = s;
    }

    return resultat;
}


Matrice Matrice::operator+(const Matrice& other)  {
    Matrice resultat(ligne, colonne);

    // Cas vecteur-colonne (broadcasting)
    if (other.colonne == 1) {
        if (ligne != other.ligne) {
            throw std::invalid_argument("Dimensions incompatibles pour addition (broadcast)");
        }

        for (int i = 0; i < ligne; i++) {
            const int base = i * colonne;
            const double val = other.m[i];
            for (int j = 0; j < colonne; j++) {
                resultat.m[base + j] = m[base + j] + val;
            }
        }
    }
    else {
        if (colonne != other.colonne || ligne != other.ligne) {
            throw std::invalid_argument("Dimensions incompatibles pour addition");
        }

        for (int i = 0; i < ligne * colonne; i++) {
            resultat.m[i] = m[i] + other.m[i];
        }
    }

    return resultat;
}


void Matrice::multiplicationMembrePartiel(const Matrice& B, Matrice& res, int debut, int fin) {
    int offset = debut * colonne;
    int size = (fin - debut) * colonne;
    for(int k = 0; k < size; k++){
        res.m[offset + k] = m[offset + k] * B.m[offset + k];
    }
}

Matrice Matrice::operator%(const Matrice& other)  {
    if (ligne != other.ligne || colonne != other.colonne) {
        throw std::invalid_argument("Dimensions incompatibles pour produit membre à membre");
    }

    Matrice result(ligne, colonne);
    std::vector<std::thread> threads;

    int numThreads = std::thread::hardware_concurrency();
    if (numThreads == 0) numThreads = 2;
    numThreads = std::min(numThreads, ligne);
    int chunk = ligne / numThreads;

    for(int t = 0; t < numThreads; t++){
        int debut = t * chunk;
        int fin = (t == numThreads - 1) ? ligne : debut + chunk;
        threads.emplace_back(
            &Matrice::multiplicationMembrePartiel,
            this,
            std::ref(other),
            std::ref(result),
            debut, fin
        );
    }

    for(auto &th : threads) th.join();

    return result;
}


Matrice Matrice::operator-(const Matrice& other){

    Matrice resultat(ligne , colonne);

    if (other.ligne !=1){
        if(colonne != other.colonne || ligne != other.ligne){
            std::cerr << "Erreur : taille incompatible" << std::endl;
            return *this;
        }
    
    
        for(int i=0 ; i<ligne * colonne ;i++){
            resultat.m[i] = m[i] - other.m[i];
        }
    }else{
        if(colonne != other.colonne){
            std::cerr << "Erreur : taille incompatible" << std::endl;
            return *this;
        }

        int base  =0;
        double val = 0;
    
        for (int i = 0; i < ligne; i++) {
            base = i * colonne;
            for (int j = 0; j < colonne; j++) {
                resultat.m[base + j] = m[base + j] - other.m[j];
            }
        }


    }
    

    return resultat;
}


Matrice& Matrice::operator*=(int n) {
    for (int i = 0; i < ligne * colonne; i++) {
        m[i] *= n;
    }
    return *this;
}



void Matrice::multiplicationPartiel(const Matrice& A, const Matrice& B, Matrice& C, int debut, int fin) {
    int n = B.ligne;
    int m = B.colonne;

    for(int i = debut; i < fin; i++){
        int rowA = i * n;
        int rowC = i * m;

        for(int j = 0; j < m; j++){
            double sum = 0;
            for(int k = 0; k < n; k++){
                sum += A.m[rowA + k] * B.m[k * m + j];
            }
            C.m[rowC + j] = sum;
        }
    }
}
Matrice Matrice::operator*(const Matrice& other) {
    if(colonne != other.ligne){
        std::cerr << "Erreur : taille incompatible" << std::endl;
        return *this; // Ajoutez un return
    }

    Matrice resultat(ligne, other.colonne);
    std::vector<std::thread> threads;

    int numThreads = std::thread::hardware_concurrency();
    if (numThreads == 0) numThreads = 2;
    numThreads = std::min(numThreads, ligne);
    int chunk = ligne / numThreads;

    for(int t = 0; t < numThreads; t++){
        int debut = t * chunk;
        int fin = (t == numThreads - 1) ? ligne : debut + chunk;
        threads.emplace_back(
            &Matrice::multiplicationPartiel,
            std::ref(*this),    // Référence à A
            std::ref(other),    // Référence à B
            std::ref(resultat), // Référence à C
            debut, fin
        );
    }

    for(auto &th : threads) th.join();

    return resultat;
}

void Matrice::setMatrice(std::vector<std::vector<double>> matrice){
    int l = matrice.size();
    int c = matrice[0].size();

    if(colonne != c || ligne != l){
        std::cerr << "Erreur : taille incompatible"<< std::endl;
    }
    
    int base = 0;
    for(int i=0 ; i<ligne ;i++){
        base = i * colonne;
        for(int j=0 ; j<colonne ; j++){
            m[base + j] = matrice[i][j];
        }
    }    
}

void Matrice::setValeur(int l , int c , double valeur){
    if (l >= 0 && l < ligne && c >= 0 && c < colonne)
        m[l * colonne + c] = valeur;

}

void Matrice::setColonne(int c) {
    colonne = c;
    m.resize(ligne * colonne, 0.0); 
}


void Matrice::setLigne(int l){
    ligne = l;
    m.resize(ligne * colonne, 0.0); 
}


int Matrice::getLigne(){
    return ligne;
}

int Matrice::getColonne(){
    return colonne;
}

void Matrice::print(){
    int base = 0;
    for (int i = 0; i < ligne; ++i) {
        base = i * colonne;
        for (int j = 0; j < colonne; ++j)
            std::cout << m[base + j] << "\t";
        std::cout << std::endl;
    }
}


double Matrice::dot(const Matrice& other){
    if (colonne != 1 || other.colonne != 1) {
        throw std::invalid_argument("Les deux matrices doivent être des vecteurs-colonnes (colonne=1)");
    }

    if (ligne != other.ligne) {
        throw std::invalid_argument("Les deux vecteurs doivent avoir le même nombre de lignes");
    }

    double result = 0.0;
    for (int i = 0; i < ligne; i++) {
        result += m[i] * other.m[i];  
    }

    return result;
}


Matrice Matrice::operator+(double n){

    Matrice resultat(ligne , colonne);

    for(int i=0 ; i<ligne * colonne ; i++){
  
        resultat.m[i] =  m[i] + n;
    }

    return resultat;
}


Matrice Matrice::operator*(double n){
   
    Matrice resultat(ligne , colonne);

    for(int i=0 ; i<ligne * colonne ; i++){
        resultat.m[i] =  m[i] * n;
    }

    return resultat;
}


Matrice Matrice::operator/(double n){

    if(n==0){
        throw std::invalid_argument("division par zéro");
    }

    Matrice resultat(ligne , colonne);

    for(int i=0 ; i<ligne * colonne ; i++){
        resultat.m[i] =  m[i] / n;
    }

    return resultat;
}


Matrice Matrice::operator-(){

    Matrice resultat(ligne , colonne);
    for(int i=0 ; i<ligne * colonne; i++){
        resultat.m[i] =  -m[i];
    }

    return resultat;
}

Matrice Matrice::log(){
    Matrice resultat(ligne , colonne);

    for(int i=0 ; i<ligne * colonne ; i++){
            resultat.m[i] = std::log(m[i]);
        
    }

    return resultat;
}

Matrice Matrice::transpose() {
    Matrice resultat(colonne, ligne);

    for (int i = 0; i < ligne; i++) {
        int rowA = i * colonne; 
        for (int j = 0; j < colonne; j++) {
            resultat.m[j * ligne + i] = m[rowA + j];
        }
    }

    return resultat;
}


double Matrice::linearSomme(){
    double n = 0;
    for(int i=0 ; i<ligne * colonne ; i++){
            n+= m[i];
        
    }

    return n;
}


Matrice& Matrice::operator=(Matrice mat){
    
    if (this != &mat) { 
        ligne = mat.ligne;
        colonne = mat.colonne;
        m = mat.m;
    }
    return *this;
}

double Matrice::getValeur(int l , int c ){
    return m[l * colonne + c];
}


void Matrice::set_random(double limit){
        std::random_device rd;
        std::mt19937 gen(rd());
        std::uniform_real_distribution<> dist(-limit, limit);

    for(int i= 0 ; i<ligne * colonne; i++){
            m[i] = dist(gen);
    }
    
}


Matrice Matrice::reciprocal(){
    Matrice resultat(ligne , colonne);

    for(int i=0; i<ligne * colonne ; i++){
            if(std::abs(m[i]) < 1e-12){
                std::cerr << "Erreur : division par zéro" << std::endl;
                resultat.m[i] = 0;
            }else {
                
                resultat.m[i] = 1.0 / m[i];
            }
        
    }

    return resultat;
}


Matrice Matrice::sqrt(){
    Matrice resultat(ligne , colonne);

    for(int i=0 ; i<ligne * colonne ; i++){
            resultat.m[i] = std::sqrt(m[i]);
    }

    return resultat;
}


Matrice Matrice::clamps(double eps) {
    Matrice resultat(ligne, colonne);

    for (int i = 0; i < ligne * colonne; i++) {
            double v = m[i];
            if (v < eps) v = eps;
            else if (v > 1.0 - eps) v = 1.0 - eps;
            resultat.m[i] = v;
    }

    return resultat;
}

