#pragma once
#include "cocos2d.h"
#include "models/CardDefs.h"   
#include <vector>

// 关卡配置结构
struct CardConfigData {
    CardFaceType cardFace;      // 用强类型枚举
    CardSuitType cardSuit;
    cocos2d::Vec2 position;
};

struct LevelConfig {
    std::vector<CardConfigData> playfieldCards;  // 主牌堆卡牌
    std::vector<CardConfigData> stackCards;      // 备用牌堆
};