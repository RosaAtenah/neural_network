#ifndef NEURAL_NETWORK_H
#define NEURAL_NETWORK_H

    #include <vector>
    #include <cstdint>
    #include "Matrice.hpp"
    #include "Params.hpp"

    class NeuralNetwork
    {
    private:
        int inputSize = 0 ;
        int outputSize = 0 ;
        int hidden = 0;
        double learningRate = 0;
        double seuil = 0;

        int batchSize;
        int classe;
        std::vector<std::vector<uint8_t>> images;
        std::vector<uint8_t> labels;

        Matrice input;
        Matrice output;
        std::vector<Matrice> weight;
        std::vector<Matrice> bias;
        std::vector<Matrice> moyenne_carre_weight;
        std::vector<Matrice> moyenne_carre_bias;

        std::vector <int> n;

    public:
        NeuralNetwork(/* args */);
        NeuralNetwork(int i , int o , int h);

        Matrice layer(Matrice X , Matrice W , Matrice B, Matrice (*func) (Matrice)); //vita
        void configLayer(); //R
        std::vector<Matrice> forward_propagation(); //F
        Params back_propagation(std::vector<Matrice> activations);
        void update(Params gradient); //R
        double log_loss(Matrice A , Matrice Y);
        Params train();
        void moyenne_carre(Params gradient);
        void prediction(Params param);
        int getInputSize(); //F
        int getOutputSize(); //R
        int getHidden(); //F
        int getBatchSize(); //F
        int getClasse(); //F
        double getLearningRate(); //R
        double getSeuil(); //R
        int predict(Matrice X);
        std::vector <int> getN(); //F
        Matrice getInput(); //R
        Matrice getOutput(); //F
        std::vector<Matrice> getWeight(); //R
        std::vector<Matrice> getBias(); //F
        void configMoyenneCarre();

        void setInputSize(int i); //R
        void setBatchSize(int i);
        void setClasse(int i);
        void setOutputSize(int o); //F
        void setHidden(int h); //R
        void setLearningRate(double l); //F
        void setSeuil(double l); //F

        void setInput(Matrice x); //R
        void setOutput(Matrice y); //F
        void setWeight(std::vector<Matrice> w); //R
        void setBias(std::vector<Matrice> b); //F
        void setN(std::vector <int> t); //R
        double cross_entropy(Matrice A , Matrice Y);
        double accuracy_score(Matrice pred, Matrice Y);


        void loadDataset(std::string filePath,std::string labelsPath);
        std::vector<std::vector<uint8_t>> readIDXImages(const std::string &filename);
        std::vector<uint8_t> readIDXLabels(const std::string &filename);
        int32_t readInt(std::ifstream &f);
        Matrice oneHotEncode(int start);
        Matrice createBatchX(int start);
        Matrice createBatchY(int start);
        // ~NeuralNetwork();

    };
        
    
#endif

//  Matrice layer(Matrice X , Matrice W , Matrice B, Matrice (*func) (Matrice)) {
//         Matrice Z = W * X + B;
//         Matrice A = func(Z); 
//         return A;
//     