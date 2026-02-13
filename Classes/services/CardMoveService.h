#pragma once
#include"models/GameModel.h"
#include "models/MoveRecord.h"

class CardMoveService {

public:
    /**
	 * @brief 判断当前是否可以回退上一步操作，若可以则更新model
     */
	static bool undoLastMove(std::vector<MoveRecord>& moveStack, GameModel& gameModel);


	/**
	 * @brief 移动主牌区卡牌到底牌区
	 */
	static void removePlayfieldCardWithStackTop(const CardModel& playfieldCard, GameModel& gameModel);


	/**
	 * @brief 判断点击主牌区卡牌是否可以和底牌消除
	 */

	static bool isCardRemovableWithStackTop(const CardModel& playfieldCard, const GameModel& gameModel);


	/**
	 * @brief 堆牌移动到底牌区的数据层操作
	 */

	static bool makeStackCardNewTop(const CardModel& stackCard, GameModel& gameModel);
};