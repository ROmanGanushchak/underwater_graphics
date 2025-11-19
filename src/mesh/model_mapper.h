#pragma once
#include <string>
#include "model.h"

namespace ModelMapper {
    Model* get(const std::string& path);
    void cleanup();
};