#pragma once

#include "models/GameModel.h"
#include "configs/loaders/LevelConfigLoader.h"
#include "models/CardModel.h"

/**
 * @brief 根据关卡配置 LevelConfig 生成运行时 GameModel 的服务类
 *
 * 职责：
 * - 读取 LevelConfig 中的主牌区、堆牌区、底牌配置
 * - 按照配置创建 CardModel，并填充到 GameModel
 * - 不处理覆盖关系和可点状态（这些交给 GameModel 的 updateXXX 函数）
 */
class GameModelFromLevelGenerator {
public:
    /**
     * @brief 从关卡配置生成 GameModel
     * @param config 关卡Id
     * @return 生成好的 GameModel（值返回）
     */
    static GameModel generateGameModel(int levelId);

private:
    // 禁止实例化，仅作为纯静态工具类使用
    GameModelFromLevelGenerator() = delete;
    ~GameModelFromLevelGenerator() = delete;
};