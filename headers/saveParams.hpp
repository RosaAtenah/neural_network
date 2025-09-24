#ifndef SAVEPARAMS_HPP
#define SAVEPARAMS_HPP

#include <string>
#include "Params.hpp"

bool saveParams( Params params, const std::string& filename);

Params getParams(const std::string& filename);
#endif

