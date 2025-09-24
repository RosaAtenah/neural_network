#ifndef PARAMS_HPP
#define PARAMS_HPP

#include <vector>
#include <string>
#include "Matrice.hpp"

struct Params {
    std::vector<Matrice> dW;
    std::vector<Matrice> db;
};

#endif
