#include "GameModelFromLevelGenerator.h"
#include"configs/models/LevelConfig.h"
#include "cocos2d.h"


GameModel GameModelFromLevelGenerator::generateGameModel(int levelId) {
    GameModel gameModel;
    // 初始化游戏模型
    // 关卡路径根据关卡ID动态拼接
    std::string levelPath = "levels/level_" + std::to_string(levelId) + ".json";

    // 1. 通过 LevelConfigLoader 读取关卡配置
    LevelConfig levelConfig = LevelConfigLoader::loadFromJsonFile(levelPath);
    std::vector<CardModel> playfieldModels;
    std::vector<CardModel> stackModels;

    int nextId = 1;

    // 主牌区
    for (const auto& cfg : levelConfig.playfieldCards) {
        CardModel model(
            nextId++,
            cfg.cardFace,
            cfg.cardSuit,
            cfg.position,
            true,   // revealed：现在都正面
            false,  // covered：后面用覆盖逻辑再算
            false   // locked：暂不考虑
        );

        playfieldModels.push_back(model);
    }

    // 备用堆
    for (const auto& cfg : levelConfig.stackCards) {
        CardModel model(
            nextId++,
            cfg.cardFace,
            cfg.cardSuit,
            cfg.position,
            true,
            false,
            false
        );
        stackModels.push_back(model);
    }

    // 底牌 = 备用堆最后一张
    CardModel stackTop(
        -1,
        CardFaceType::CFT_ACE,
        CardSuitType::CST_SPADES,
        cocos2d::Vec2()
    );
    if (!stackModels.empty()) {
        stackTop = stackModels.back();
        stackModels.pop_back();   // 最后一张变底牌，其余留在备用堆
    }

    gameModel.reset(playfieldModels, stackModels, stackTop);
    cocos2d::log("GameModel::initFromLevelConfig playfield=%d, stack=%d",
        (int)playfieldModels.size(),
        (int)stackModels.size());
    return gameModel;
}

