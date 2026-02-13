#pragma once
#include "configs/models/LevelConfig.h"
#include <string>

class LevelConfigLoader {
public:
    static LevelConfig loadFromJsonFile(const std::string& filePath);
};