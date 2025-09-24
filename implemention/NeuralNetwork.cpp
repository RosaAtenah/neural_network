#include "../headers/NeuralNetwork.hpp"
#include "../headers/Matrice.hpp"
#include "Activations.cpp"
#include <iostream>
#include <fstream>

NeuralNetwork::NeuralNetwork(/* args */)
{
}

NeuralNetwork::NeuralNetwork(int i , int o , int h){
    inputSize = i;
    outputSize = o;
    hidden = h;

}

int32_t NeuralNetwork::readInt(std::ifstream &f) {
    unsigned char bytes[4];
    f.read((char*)bytes, 4);
    return (int32_t)((bytes[0] << 24) | (bytes[1] << 16) | (bytes[2] << 8) | bytes[3]);
}

std::vector<std::vector<uint8_t>> NeuralNetwork::readIDXImages(const std::string &filename) {
    std::ifstream f(filename, std::ios::binary);
    if (!f.is_open()) throw std::runtime_error("Impossible d'ouvrir " + filename);

    int magic = readInt(f);
    int numImages = readInt(f);
    int numRows = readInt(f);
    int numCols = readInt(f);

    std::vector<std::vector<uint8_t>> images(numImages, std::vector<uint8_t>(numRows * numCols));

    for (int i = 0; i < numImages; i++) {
        f.read((char*)images[i].data(), numRows * numCols);
    }
    return images;
}

std::vector<uint8_t> NeuralNetwork::readIDXLabels(const std::string &filename) {
    std::ifstream f(filename, std::ios::binary);
    if (!f.is_open()) throw std::runtime_error("Impossible d'ouvrir " + filename);

    int magic = readInt(f);
    int numLabels = readInt(f);

    std::vector<uint8_t> labels(numLabels);
    f.read((char*)labels.data(), numLabels);
    return labels;
}

void NeuralNetwork::loadDataset(std::string filePath,std::string labelsPath){
    images = readIDXImages(filePath);
    labels = readIDXLabels(labelsPath);
}

Matrice NeuralNetwork::oneHotEncode(int start){
    int N = batchSize;
    Matrice Y(classe, N);  

    for (int i = 0; i < N; i++) {
    int cls = labels[start + i];  
    if (cls >= 0 && cls < classe) {
        Y.setValeur(cls, i, 1.0);
    }
    }
    return Y;
}

Matrice NeuralNetwork::createBatchX(int start){
    int img_size = images[0].size();
    Matrice X(img_size, batchSize);

    for (int j = 0; j < batchSize; j++) {
        for (int i = 0; i < img_size; i++) {
            X.setValeur(i, j, images[start + j][i] / 255.0);
        }
    }
    return X;
}

Matrice NeuralNetwork::createBatchY(int start){
    Matrice Y(classe, batchSize);
    for (int j = 0; j < batchSize; j++) {
        int label = labels[start + j];
        Y.setValeur(label, j, 1.0);  
    }
    return Y;
}

// void NeuralNetwork::configLayer(){
//     for(int i =0 ; i<n.size()-1 ; i++){
//         weight.push_back(Matrice(n[i+1] , n[i]));
//         moyenne_carre_weight.push_back(Matrice(n[i+1] , n[i]));
//     }

//     for(int i =1 ; i<n.size(); i++){
//         bias.push_back(Matrice(n[i] , 1));
//         moyenne_carre_bias.push_back(Matrice(n[i] , 1));
//     }

//     for(int i =0 ; i< weight.size() ; i++){
//         weight[i].set_random(0.5);
//     }

//     for(int i =1 ; i< bias.size(); i++){
//         bias[i].set_random(0.5);
//     }
    
// }


void NeuralNetwork::configMoyenneCarre(){
    for(int i = 0; i < n.size()-1; i++){
        moyenne_carre_weight.push_back(Matrice(n[i+1] , n[i]));

    }

    for(int i = 1; i < n.size(); i++){
        moyenne_carre_bias.push_back(Matrice(n[i] , 1));

    }
}


void NeuralNetwork::configLayer(){
    for(int i = 0; i < n.size()-1; i++){
        weight.push_back(Matrice(n[i+1], n[i]));
        moyenne_carre_weight.push_back(Matrice(n[i+1] , n[i]));

    }

    for(int i = 1; i < n.size(); i++){
        bias.push_back(Matrice(n[i], 1));
        moyenne_carre_bias.push_back(Matrice(n[i] , 1));

    }

    for(int i = 0; i < weight.size(); i++){
        int fan_in = n[i];      
        int fan_out = n[i+1];
        double limit = std::sqrt(6.0 / (fan_in + fan_out));
        weight[i].set_random(limit);
    }

    for(int i = 0; i < bias.size(); i++){  
        int fan_in = n[i+1];    
        int fan_out = (i+2 < n.size()) ? n[i+2] : n[i+1];
        double limit = std::sqrt(6.0 / (fan_in + fan_out));
        bias[i].set_random(limit);
    }
}


void NeuralNetwork::update(Params gradient){
    Matrice vt;
    double e = 1e-8;
    for(int i =0 ; i< weight.size() ; i++){
        vt = (moyenne_carre_weight[i] + e).sqrt();
        weight[i] = weight[i] - (gradient.dW[i] % (vt.reciprocal() * learningRate)) ;
    }

    for(int i =0 ; i< bias.size() ; i++){
        vt = (moyenne_carre_bias[i] + e).sqrt();
        bias[i] = bias[i] - (gradient.db[i] % (vt.reciprocal() * learningRate)) ;
    }
}


// void NeuralNetwork::update(Params gradient){
//     for(int i = 0; i < weight.size(); i++){
//         weight[i] = weight[i] - (gradient.dW[i] * learningRate);
//     }
//     for(int i = 0; i < bias.size(); i++){
//         bias[i] = bias[i] - (gradient.db[i] * learningRate);
//     }
// }

int NeuralNetwork::getOutputSize(){
    return outputSize;
}

double NeuralNetwork::getLearningRate(){
    return learningRate;
}

double NeuralNetwork::getSeuil(){
    return seuil;
}


Matrice NeuralNetwork::getInput(){
    return input;
}

std::vector<Matrice> NeuralNetwork::getWeight(){
    return weight;
}

void NeuralNetwork::setInputSize(int i){
    inputSize = i;
}

void NeuralNetwork::setHidden(int h){
    hidden = h;
}

void NeuralNetwork::setBatchSize(int b){
    batchSize = b;
}

void NeuralNetwork::setClasse(int c){
    classe = c;
}

void NeuralNetwork::setInput(Matrice x){
    input = x;
}

void NeuralNetwork::setWeight(std::vector<Matrice> w){
    weight = w;
}


void NeuralNetwork::setN(std::vector <int> t){
    n = t;
}

int NeuralNetwork::getInputSize()
{
    return inputSize;
}

int NeuralNetwork::getHidden()
{
     return hidden;
}

std::vector<int> NeuralNetwork::getN()
{
     return n;
}

Matrice NeuralNetwork::getOutput()
{
    return output;
}

std::vector<Matrice> NeuralNetwork::getBias()
{
    return bias;
}

void NeuralNetwork::setOutputSize(int o)
{
    outputSize = o;
}

void NeuralNetwork::setLearningRate(double l)
{
    learningRate = l;
}

void NeuralNetwork::setSeuil(double l)
{
    seuil = l;
}

void NeuralNetwork::setOutput(Matrice y)
{
    output = y;
}

void NeuralNetwork::setBias(std::vector<Matrice> b)
{
    bias = b;
}

Matrice NeuralNetwork::layer(Matrice X , Matrice W , Matrice B, Matrice (*func) (Matrice))
{
    Matrice Z = W * X + B;
    Matrice A = func(Z); 
    return A;
}

std::vector<Matrice> NeuralNetwork::forward_propagation()
{
    std::vector<Matrice> activations;
    Matrice A = input;
    activations.push_back(A);

    for (int i = 0; i < weight.size(); i++)
    {
        if (i == weight.size() - 1) {
            A = layer(A, weight[i], bias[i], Activations::softmax); // Dernière couche → Softmax

        } else {
            A = layer(A, weight[i], bias[i], Activations::sigmoid); // Couches cachées → Sigmoid
        }
        activations.push_back(A);
    }
    return activations;
}

Params NeuralNetwork::back_propagation(std::vector<Matrice> activations){
    Params gradient;
    Matrice dZ;
    int n = weight.size();
    std::vector<Matrice> dW(n);
    std::vector<Matrice> db(n);
    activations.erase(activations.begin());
    Matrice Af = activations.back();
    dZ = (Af - output) ;

    Matrice sigmoid_derivative;
    for(int i = n-1; i>0 ; i--){

        dW[i] = (dZ * (activations[i-1].transpose())) ;
        db[i] = dZ.sumColumn() ;
        sigmoid_derivative = activations[i-1] % (activations[i-1] * (-1) + 1);
        dZ = (weight[i].transpose() * dZ) % sigmoid_derivative;
    }

    dW[0] = (dZ * (input.transpose()));
    db[0] = dZ.sumColumn();
    
    
    gradient.dW = dW;
    gradient.db = db;

    return gradient;
}


double NeuralNetwork::log_loss(Matrice A , Matrice Y){

        A = A.transpose();
        Y = Y.transpose();

    int l = A.getLigne();
    double LogLoss = 999;
    Matrice temp1(l,1);
    Matrice temp2(l,1);
    double eps = 1e-15;


    temp1 = -Y +1;
    temp2 = -A +1;
    
    Matrice A_safe = A.clamps(eps);
    Matrice temp2_safe = temp2.clamps(eps);

    double t = Y.dot(A_safe.log());
    double t2 = temp1.dot(temp2_safe.log());
    LogLoss = -(t + t2)  / l;

    return LogLoss;

}


double NeuralNetwork::cross_entropy(Matrice A, Matrice Y) {
    A = A.transpose();
    Y = Y.transpose();
    
    double eps = 1e-15;
    double m = double(A.getLigne());
    double crossEntropy = 0.0;
    
    for (int i = 0; i < A.getLigne(); i++) {
        for (int j = 0; j < A.getColonne(); j++) {
            if (Y.getValeur(i, j) > 0.5) { // Classe vraie
                double p = A.getValeur(i, j);
                p = std::max(eps, std::min(1.0 - eps, p));
                crossEntropy += std::log(p);
                break;
            }
        }
    }
    
    return -crossEntropy / m;
}


void NeuralNetwork::moyenne_carre(Params gradient){
    double beta = 0.9;
    for(int i =0 ; i< weight.size() ; i++){
        moyenne_carre_weight[i] = (moyenne_carre_weight[i] * beta) + (gradient.dW[i] % gradient.dW[i]) * (1-beta);
    }

    for(int i =0 ; i< bias.size() ; i++){
        moyenne_carre_bias[i] = (moyenne_carre_bias[i] * beta) + (gradient.db[i] % gradient.db[i]) * (1-beta);
    }   
}


Params NeuralNetwork::train(){
    Params gradient;
    Params param;
    std::vector<Matrice> activations;
    double LogLoss = 999;
    int iteration = 0;
    int epoch = 5;
    int num_batches = images.size() / batchSize;
    double lossBatch = 0;
    
    while (iteration < epoch) {
        std::cout << "Epoch " << iteration + 1 << "/" << epoch << std::endl;
        double epochLoss = 0.0;

        // Phase d'entraînement
        for (int b = 0; b < num_batches; b++) {
            int start = b * batchSize;
            input = createBatchX(start);
            output = createBatchY(start);

            activations = forward_propagation();
            lossBatch = cross_entropy(activations.back(), output);
            epochLoss += lossBatch;
            
            gradient = back_propagation(activations);
            moyenne_carre(gradient);
            update(gradient);

            if (b % 100 == 0) {
                std::cout << "Batch " << b << ", Loss: " << lossBatch << std::endl;
            }
        }

        // Calcul de la loss moyenne de l'époque
        epochLoss /= num_batches;
        std::cout << "Epoch Loss: " << epochLoss << std::endl;

        if(iteration == epoch -1 ) {
            // Phase d'évaluation sur tous les batches
            int totalCorrect = 0;
            int totalSamples = 0;
            double totalAccuracyLoss = 0.0;
            
                std::cout << "Evaluating on all batches..." << std::endl;

                for (int b = 0; b < num_batches; b++) {
                    int start = b * batchSize;
                    input = createBatchX(start);
                    output = createBatchY(start);

                    // Forward
                    std::vector<Matrice> eval_activations = forward_propagation();
                    Matrice pred = eval_activations.back();
                    
                    // Transposer pour avoir échantillons en lignes, classes en colonnes
                    Matrice pred_transposed = pred.transpose();
                    Matrice Y_transposed = output.transpose();
                    
                    // Calculer accuracy pour ce batch
                    int batchCorrect = 0;
                    int batchSize_actual = pred_transposed.getLigne();
                    
                    for (int i = 0; i < batchSize_actual; i++) {
                        // Trouver la classe prédite
                        int predClass = 0;
                        double maxVal = pred_transposed.getValeur(i, 0);
                        for (int j = 1; j < pred_transposed.getColonne(); j++) {
                            if (pred_transposed.getValeur(i, j) > maxVal) {
                                maxVal = pred_transposed.getValeur(i, j);
                                predClass = j;
                            }
                        }

                        // Trouver la vraie classe
                        int trueClass = 0;
                        double maxY = Y_transposed.getValeur(i, 0);
                        for (int j = 1; j < Y_transposed.getColonne(); j++) {
                            if (Y_transposed.getValeur(i, j) > maxY) {
                                maxY = Y_transposed.getValeur(i, j);
                                trueClass = j;
                            }
                        }

                        if (predClass == trueClass) batchCorrect++;
                    }
                    
                    totalCorrect += batchCorrect;
                    totalSamples += batchSize_actual;
                    
                    // Loss pour ce batch d'évaluation
                    totalAccuracyLoss += cross_entropy(pred, output);
                }
                
                // Calculer et afficher l'accuracy globale
                double globalAccuracy = static_cast<double>(totalCorrect) / totalSamples;
                double avgAccuracyLoss = totalAccuracyLoss / num_batches;
                
                std::cout << "Epoch " << iteration + 1 << " Results:" << std::endl;
                std::cout << "  Training Loss: " << epochLoss << std::endl;
                std::cout << "  Validation Loss: " << avgAccuracyLoss << std::endl;
                std::cout << "  Accuracy: " << globalAccuracy * 100 << "% (" 
                        << totalCorrect << "/" << totalSamples << ")" << std::endl;
                std::cout << "----------------------------------------" << std::endl;
                
        }

        iteration++;
    }
    
    std::cout << "Training completed!" << std::endl;

    param.dW = weight;
    param.db = bias;
    return param;
}

int NeuralNetwork::predict(Matrice X) {

    input = X;
    std::cout << input.getColonne() << std::endl;
    std::cout << input.getLigne() << std::endl;

    std::vector<Matrice> activations = forward_propagation();

    Matrice pred = activations.back();

    // Trouver l’index de la classe la plus probable (argmax)
    int maxIdx = 0;
    double maxVal = pred.getValeur(0, 0);

    int rows = pred.getLigne();
    int cols = pred.getColonne();

    std::cout << pred.getColonne() << std::endl;
    std::cout << pred.getLigne() << std::endl;

    
    if (rows * cols != 62) {
        std::cerr << "ERREUR: Sortie doit avoir 62 éléments, trouvé " << (rows*cols) << std::endl;
        return 0;
    }

    pred = pred.transpose();

    for (int i = 1; i < pred.getLigne(); i++) {
        if (pred.getValeur(i, 0) > maxVal) {
            maxVal = pred.getValeur(i, 0);
            maxIdx = i;
        }
    }

    return maxIdx; // retourne l'index de la classe prédite
}

// void NeuralNetwork::prediction(Params param){
//         weight = param.dW;
//         bias  = param.db;

//         std::vector<Matrice> activations;   
//         activations = forward_propagation();


//         Matrice pred = activations.back();

//         for (int i = 0; i < pred.getLigne(); i++) {
//             int maxIdx = 0;
//             double maxVal = pred.getValeur(i,0);
//             for (int j = 1; j < pred.getColonne(); j++) {
//                 if (pred.getValeur(i,j) > maxVal) {
//                     maxVal = pred.getValeur(i,j);
//                     maxIdx = j;
//                 }
//             }

//             for (int j = 0; j < pred.getColonne(); j++) {
//                 pred.setValeur(i,j, j == maxIdx ? 1.0 : 0.0);
//             }
//         }
//         std::cout << "Prédictions binaires :\n";
//         pred.print();

//         std::cout << "Valeurs attendues (Y) :\n";
//         output.print();

    
// }

double NeuralNetwork::accuracy_score(Matrice pred, Matrice Y) {
    int correct = 0;
    int m = pred.getLigne();
    
    for (int i = 0; i < m; i++) {
        int predClass = 0;
        double maxVal = pred.getValeur(i, 0);
        for (int j = 1; j < pred.getColonne(); j++) {
            if (pred.getValeur(i, j) > maxVal) {
                maxVal = pred.getValeur(i, j);
                predClass = j;
            }
        }

        int trueClass = 0;
        double maxY = Y.getValeur(i, 0);
        for (int j = 1; j < Y.getColonne(); j++) {
            if (Y.getValeur(i, j) > maxY) {
                maxY = Y.getValeur(i, j);
                trueClass = j;
            }
        }

        if (predClass == trueClass) correct++;
    }

    return static_cast<double>(correct) / m;
}
