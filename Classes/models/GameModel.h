#pragma once

#include "models/CardModel.h"
#include "configs/models/LevelConfig.h"
#include <vector>

/**
 * @class GameModel
 * @brief 游戏数据层核心类，用于管理当前局面的所有卡牌及牌局状态
 * 使用场景：
 *  - 控制器/场景读取与更新（主牌区、备用堆、底牌）
 *  - 服务层根据关卡配置初始化
 * 设计约束：仅包含轻量数据操作与查询；私有成员以`_`开头
 */
class GameModel {
public:
    GameModel();


    /**
     * @brief 重置当前牌局所有区域
     */
    void reset(
        const std::vector<CardModel>& playfieldCards,
        const std::vector<CardModel>& stackCards,
        const CardModel& stackTopCard
    );

    // --- 查询 ---
    const std::vector<CardModel>& getPlayfieldCards() const;
    const std::vector<CardModel>& getStackCards() const;
    const CardModel& getStackTopCard() const;


    // --- 变更 ---
    bool removePlayfieldCard(int cardId);
    void setStackTopCard(const CardModel& newCard);


    /**
     * @brief 从备用堆弹出一张牌（为空返回无效占位卡）
     */
    CardModel popStackCard();

    /**
     * @brief 在主牌区查找指定id的卡牌
     */
    CardModel* findPlayfieldCard(int cardId);



    /// 根据 cardId 在堆牌中查找对应的卡牌，找不到返回 nullptr
    CardModel* findStackCard(int cardId);

    /// 根据 cardId 从堆牌中删除一张牌，成功返回 true，否则 false
    bool removeStackCard(int cardId);


    /**
    * @brief 主牌区覆盖规则：
    * 以 x=540 为分界，同一侧中 y 最小的牌视为最上层（未覆盖），其余为被覆盖
    */
    void updatePlayfieldCoveredBySideAndY(float splitX);

    /**
    * @brief 堆牌区覆盖规则：
    * 越右的优先级越高
    */
    void updateStackCoveredByRightMost();



    /*
    * @brief 将一张牌插入到堆牌区,回退时使用
    */
	void insertStackCard(const CardModel& card);

    /**
    * @brief 将一张牌插入到主牌区,回退时使用
    */
	void insertPlayfieldCard(const CardModel& card);


    /**
    * @brief 设置底牌
    */
	void setStackTopCardModel(const CardModel& card);
	


private:
    std::vector<CardModel> _playfieldCards;   ///< 主牌区
    std::vector<CardModel> _stackCards;       ///< 备用堆（不含当前底牌）
    CardModel _stackTopCard;                  ///< 底牌区当前牌
};