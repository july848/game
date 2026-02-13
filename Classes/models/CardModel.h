#pragma once

#include "models/CardDefs.h"
#include "cocos2d.h"

/**
 * @class CardModel
 * @brief 数据层卡牌对象，封装一张卡牌的所有逻辑属性和状态
 *
 * CardModel 是“牌局业务数据层”的基础结构，负责记录单张卡牌在游戏中的面值、花色、坐标及可操作性等状态。
 * 本类不直接承担UI显示，仅用于业务层或控制器操作。
 * 可在主牌堆、备用堆、底牌区等逻辑牌组中引用。
 */
class CardModel {
public:
    /**
     * @brief 构造函数，初始化一张卡牌的全部属性
     * @param id               卡牌唯一标识符
     * @param face             牌面值（见CardDefs.h：CardFaceType）
     * @param suit             牌花色（见CardDefs.h：CardSuitType）
     * @param position         所在画布（设计分辨率坐标系）上的逻辑坐标
     * @param revealed         是否已翻开（true:明牌, false:暗牌）
     * @param covered          是否被覆盖（上方存在其他卡牌，无法直接操作）
     * @param locked           是否锁定（不可操作或临时禁止交互）
     */
    CardModel(
        int id,
        CardFaceType face,
        CardSuitType suit,
        const cocos2d::Vec2& position,
        bool revealed = true,
        bool covered = false,
        bool locked = false
    );

    // --- 公共方法 ---

    /**
     * @brief 获得卡牌唯一ID
     * @return 卡牌id
     */
    int getId() const;

    /**
     * @brief 获取牌面类型（如Ace, Two, ... King）
     */
    CardFaceType getFace() const;

    /**
     * @brief 获取牌花色类型（如Spade, Heart, ...）
     */
    CardSuitType getSuit() const;

    /**
     * @brief 获取卡牌当前逻辑位置（以设计分辨率坐标系）
     */
    cocos2d::Vec2 getPosition() const;

    /**
     * @brief 设置卡牌逻辑位置
     * @param position 新的坐标
     */
    void setPosition(const cocos2d::Vec2& position);

    /**
     * @brief 是否已翻开（明牌）
     */
    bool isRevealed() const;

    /**
     * @brief 设置翻开状态
     * @param revealed 是否为明牌
     */
    void setRevealed(bool revealed);

    /**
     * @brief 是否被选中（可参与消除或拖拽）
     */
    bool isSelected() const;

    /**
     * @brief 设置选中状态
     * @param selected true:选中, false:未选中
     */
    void setSelected(bool selected);

    /**
     * @brief 是否被覆盖（有上方牌挡住）
     */
    bool isCovered() const;

    /**
     * @brief 设置覆盖状态
     * @param covered true:受覆盖, false:无遮挡
     */
    void setCovered(bool covered);

    /**
     * @brief 是否已锁定（不可操作或动画中）
     */
    bool isLocked() const;

    /**
     * @brief 设置锁定状态
     * @param locked true:锁定, false:可操作
     */
    void setLocked(bool locked);

    /**
     * @brief 判定当前卡牌能否被玩家点击/操作
     * （要求已翻开、未被覆盖、未锁定）
     */
    bool isClickable() const;

    /**
     * @brief 判定能否与另一张牌进行消除（如牌面差值为1、可操作等）
     *
     * @param other 另一张卡牌对象
     * @return true:可消除, false:不可消除
     */
    bool canEliminateWith(const CardModel& other) const;





private:
    int _id;                       ///< 卡牌唯一标识符
    CardFaceType _face;            ///< 牌面类型
    CardSuitType _suit;            ///< 花色类型
    cocos2d::Vec2 _position;       ///< 所在设计分辨率坐标

    bool _revealed;                ///< 是否已翻开
    bool _selected;                ///< 是否被选中
    bool _covered;                 ///< 是否被覆盖
    bool _locked;                  ///< 是否锁定/不可操作

};