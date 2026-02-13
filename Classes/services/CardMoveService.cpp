#include "services/CardMoveService.h"

bool CardMoveService::undoLastMove(std::vector<MoveRecord>& moveStack, GameModel& gameModel) {
	size_t size = moveStack.size();
	CCLOG("undoLastMove: stack size=%zu", size);
	
	if (size <= 1) {
		return false;
	}

	MoveRecord last = moveStack.back();
	MoveRecord prev = moveStack[size - 2];

	if (last.fromPlayfield == true) {
		gameModel.insertPlayfieldCard(last.movedCard);
	} else {
		gameModel.insertStackCard(last.movedCard);
	}

	gameModel.setStackTopCardModel(prev.movedCard);
	
	float split = 432.0f;
	gameModel.updatePlayfieldCoveredBySideAndY(split);
	gameModel.updateStackCoveredByRightMost();
	
	return true;
}

void CardMoveService::removePlayfieldCardWithStackTop(const CardModel& playfieldCard, GameModel& gameModel) {
	int id = playfieldCard.getId();
	bool ok = gameModel.removePlayfieldCard(id);
	
	if (ok == false) {
		CCLOG("CardMoveService::removePlayfieldCardWithStackTop: remove failed, id=%d", id);
		return;
	}

	gameModel.setStackTopCard(playfieldCard);
	float center = 432.0f;
	gameModel.updatePlayfieldCoveredBySideAndY(center);
}


bool CardMoveService::isCardRemovableWithStackTop(const CardModel& playfieldCard, const GameModel& gameModel) {
	CardModel stackTop = gameModel.getStackTopCard();

	int playValue = static_cast<int>(playfieldCard.getFace()) + 1;
	int stackValue = static_cast<int>(stackTop.getFace()) + 1;
	int diff = std::abs(playValue - stackValue);

	bool uncovered = playfieldCard.isCovered() == false;
	bool adjacent = (diff == 1);
	
	if (uncovered == true && adjacent == true) {
		return true;
	}

	CCLOG("isCardRemovableWithStackTop: playfieldCard id=%d, face=%d; stackTop id=%d, face=%d", 
		playfieldCard.getId(), playValue, stackTop.getId(), stackValue);
	return false;
}


bool CardMoveService::makeStackCardNewTop(const CardModel& stackCard, GameModel& gameModel) {
	const int targetCardId = stackCard.getId();

	// 1. 从堆牌数据中移除这张牌
	const bool success = gameModel.removeStackCard(targetCardId);
	if (!success) {
		CCLOG("CardMoveService::makeStackCardNewTop: remove stack card failed, id=%d", targetCardId);
		return false;
	}

	// 2. 设置为新的底牌
	gameModel.setStackTopCard(stackCard);

	// 3. 堆牌区重算“谁是最右边那张”
	gameModel.updateStackCoveredByRightMost();
	return true;
}