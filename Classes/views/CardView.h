/**
 * @class CardView
 * @brief 卡牌视图类，负责组合并展示单张卡牌的所有资源（底板、大号、小号、花色）。
 *        支持模型和控制器的只读指针，UI内不允许改数据，仅负责表现和动画。
 *        用于游戏场景卡牌UI展示与交互。
 */
#pragma once

#include "cocos2d.h"
#include "models/CardDefs.h"

class CardModel;
class CardController;

class CardView : public cocos2d::Node {
public:
    /**
     * 创建一个卡牌视图节点
     * @param cardId 卡牌唯一标识符
     * @param face 卡牌面值枚举
     * @param suit 卡牌花色枚举
     * @param pos 卡牌世界坐标
     * @return 创建的CardView节点指针
     */
    static CardView* create(int cardId, CardFaceType face, CardSuitType suit, const cocos2d::Vec2& pos);

    /**
     * 初始化视图节点
     * @return 是否初始化成功
     */
    virtual bool init() override;

    /**
     * 只读绑定数据模型
     * @param cardModel 卡牌数据模型指针
     */
    void setCardModel(const CardModel* cardModel);

    /**
     * 只读绑定控制器
     * @param cardController 卡牌控制器指针
     */
    void setCardController(const CardController* cardController);



    /**
    * @brief 设置卡牌点击回调
    * @param callback 回调函数，参数为卡牌唯一编号
    */
    void setClickCallback(const std::function<void(int)>& callback);

private:
    int _cardId;                             ///< 卡牌唯一编号
    CardFaceType _cardFace;                  ///< 卡牌面值
    CardSuitType _cardSuit;                  ///< 卡牌花色
    const CardModel* _cardModel = nullptr;   ///< 数据模型指针

    cocos2d::Sprite* _bgSprite = nullptr;        ///< 卡牌底图
    cocos2d::Sprite* _bigNumSprite = nullptr;    ///< 大号数字
    cocos2d::Sprite* _smallNumSprite = nullptr;  ///< 小号数字
    cocos2d::Sprite* _suitSprite = nullptr;      ///< 花色



    std::function<void(int)> _clickCallback; ///< 点击回调函数

    /**
     * 组合卡牌各UI元素
     */
    void _composeCardElements();

};