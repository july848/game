#pragma once

#include "cocos2d.h"
#include "models/GameModel.h"
#include "configs/models/LevelConfig.h"
#include "views/CardView.h"
#include"models/MoveRecord.h"


/**
 * @class GameView
 * @brief 游戏主场景类，负责连接 GameModel 与卡牌视图层，并完成局面的基础展示。
 *
 * GameView 主要职责：
 * - 加载关卡配置并初始化 GameModel；
 * - 根据 GameModel 创建并布局主牌区与堆牌区的 CardView；
 * - 作为后续输入交互与控制器（GameController）的承载场景。
 */
class GameView : public cocos2d::Scene {
public:
    /**
     * @brief 创建并返回一个已经初始化完成的 GameView 实例
     * @return GameView 指针
     */
    static GameView* createScene();

    /**
     * @brief 场景初始化接口
     * @return 初始化是否成功
     */
    virtual bool init() override;


    // 由外部GameController注入 Undo 回调
    void setUndoCallback(const std::function<void()>& cb) {
        _onUndoClicked = cb;
    }
    // 由外部GameController注入 堆牌点击回调
    void setStackCardClickCallback(const std::function<void(int)>& cb) {
        _onStackCardClicked = cb;
    }
	// 由外部GameController注入 主牌点击回调
    void setPlayfieldCardClickCallback(const std::function<void(int)>& cb) {
        _onPlayfieldCardClicked = cb;
    }
    CREATE_FUNC(GameView);


    /**
  * @brief 不匹配抖动卡牌
  *
  */
    void shakeCard(int cardId);
    /**
    * @brief 根据数据模型初始化视图
      *
    */
    void initWithModel(const GameModel* gameModel);

    /**
     * 当手牌发生变化时，更新手牌视图
     */

    void onPlayfieldCardRemoved(int cardId);

    /**
     * 当堆顶牌发生变化时，更新堆顶视图
     */
    void onStackTopChanged(const CardModel& newTop);

    /**
* @brief 回退卡牌视图
*@param moveRecord 回退的移动记录
* @param model      上一张底牌模型
*/
    void refreshCardViews(MoveRecord moveRecord, CardModel& newTopModel);


private:

    std::function<void()> _onUndoClicked;  ///< Undo 按钮点击回调
    std::function<void(int)> _onStackCardClicked;///< 堆牌点击回调
    std::function<void(int)> _onPlayfieldCardClicked;///< 主牌点击回调


    //CardView 视图缩放比例常量
    static const float kCardScale;



    std::unordered_map<int, CardView*> _playfieldViews; ///< 主牌区 cardId -> 视图

    CardView* _stackTopView = nullptr;                  ///< 当前底牌视图

    std::unordered_map<int, CardView*> _stackViews;     ///< 堆牌区 cardId -> 视图

	const GameModel* _gameModel = nullptr;  ///< 只读绑定的数据模型指针





    /**
    * @brief 初始化背景
    *
    * 为主牌区和手牌区背景填充颜色，提升视觉效果。
    */

    void _initBackground();


    /**
     * @brief 根据 GameModel 创建主牌区的 CardView 视图
     *
     * 遍历 GameModel 中的主牌数据，为每一张牌实例化一个 CardView，
     * 并根据 CardModel 提供的坐标设置其在场景中的位置。
     */
    void _createPlayfieldViews();

    /**
     * @brief 根据 GameModel 创建备用堆区域的 CardView 视图
     *
     * 使用 GameModel 中的堆牌数据，在场景下方区域创建对应的 CardView。
     */
    void _createStackViews();

    /**
     * @brief 根据 GameModel 创建底牌区的 CardView 视图
     *
     * 将当前 GameModel 中的底牌渲染到场景底部区域，作为可见的当前基准牌。
     */
    void _createStackTopView();




    /**
     * @brief 为指定节点创建并执行移动动画
     * @param targetNode 需要移动的节点指针
     * @param targetPos  目标位置
     * @param duration   移动时长（秒）
     */
    void _runMoveToAnimation(cocos2d::Node* targetNode,
        const cocos2d::Vec2& targetPos,
        float duration);

    /**
   * @brief 创建底牌区的回退按钮
   *
   */
    void _createUndoButton();


 
    

};


