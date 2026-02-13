#pragma once

#include "models/GameModel.h"
#include "views/GameView.h"
#include <functional>
#include"services/GameModelFromLevelGenerator.h"

#include"services/CardMoveService.h"

#include"models/MoveRecord.h"

/**
 * @class GameController
 * @brief 游戏逻辑控制器
 *
 * 负责响应玩家操作（点击主牌区、点击堆牌区），
 * 按照规则更新 GameModel 的数据状态（如消除主牌、翻开堆牌成为底牌），
 * 并通过回调将“发生的事件”通知给视图层（如 GameScene），
 * 由视图层决定如何播放动画与更新 UI。
 */
class GameController {
public:
    GameView* gameView = nullptr;  ///< 游戏视图指针，用于显示游戏界面

 
    /**
     * @brief 处理主牌区卡牌点击
     * @param cardId 被点击主牌的唯一编号
     */
    void handlePlayfieldCardClick(int cardId);

    /**
     * @brief 处理堆牌区卡牌点击
     * @param cardId 被点击堆牌的唯一编号
     */
    void handleStackCardClick(int cardId);


    /**
     * @brief 回退上一步操作
     * 
     * 从移动栈中取出最后一步操作，恢复游戏状态
     */
    void undoLastMove();
    
    /**
     * @brief 添加回退记录到移动栈
     * @param moveRecord 移动记录，包含卡牌移动信息
     */
    void addUndoMove(const MoveRecord& moveRecord);

    /**
     * @brief 开始游戏，初始化指定关卡
     * @param levelId 关卡ID，用于加载对应关卡配置
     */
    void startGame(int levelId);


private:

    std::vector<MoveRecord> _moveStack;  ///< 移动记录栈，用于实现撤销功能

    GameModel _gameModel;  ///< 游戏数据模型，存储当前游戏状态


    /// 执行“主牌与底牌消除”的数据层操作
    void _removePlayfieldCardWithStackTop(const CardModel& playfieldCard);

    /// 堆牌区：将指定堆牌设为新的底牌（数据层）并通过回调通知视图层
    void _makeStackCardNewTop(const CardModel& stackCard);


    /**
     * @brief 绑定视图回调函数
     * 
     * 将GameController的回调函数绑定到GameView，实现视图与控制器之间的通信
     */
    void _bindViewCallbacks();

};