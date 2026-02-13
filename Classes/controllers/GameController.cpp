#include "controllers/GameController.h"
#include "cocos2d.h"
#include "configs/loaders/LevelConfigLoader.h"

USING_NS_CC;

void GameController::_removePlayfieldCardWithStackTop(const CardModel& playfieldCard) {
	const int cardId = playfieldCard.getId();
	
	CardMoveService::removePlayfieldCardWithStackTop(playfieldCard, _gameModel);
	
	if (gameView != nullptr) {
		gameView->onPlayfieldCardRemoved(cardId);
	}
	
	CCLOG("GameController: removed playfield card id=%d, set as new stack top", cardId);
}

void GameController::handlePlayfieldCardClick(int cardId) {
	CardModel* clickedCard = _gameModel.findPlayfieldCard(cardId);
	
	if (clickedCard == nullptr) {
		CCLOG("GameController::handlePlayfieldCardClick: card not found, id=%d", cardId);
		return;
	}

	bool removable = CardMoveService::isCardRemovableWithStackTop(*clickedCard, _gameModel);
	if (removable == false) {
		if (gameView != nullptr) {
			gameView->shakeCard(cardId);
		}
		CCLOG("GameController::handlePlayfieldCardClick: card not removable with stack top, id=%d", cardId);
		return;
	}

	MoveRecord record(*clickedCard, true);
	_moveStack.push_back(record);
	
	_removePlayfieldCardWithStackTop(*clickedCard);
}

void GameController::handleStackCardClick(int cardId) {
	CardModel* clickedStackCard = _gameModel.findStackCard(cardId);
	
	if (clickedStackCard == nullptr) {
		CCLOG("GameController::handleStackCardClick: stack card not found, id=%d", cardId);
		return;
	}

	if (clickedStackCard->isCovered() == true) {
		if (gameView != nullptr) {
			gameView->shakeCard(cardId);
		}
		CCLOG("GameController::handleStackCardClick: stack card is covered, id=%d", cardId);
		return;
	}

	MoveRecord record(*clickedStackCard, false);
	_moveStack.push_back(record);
	
	_makeStackCardNewTop(*clickedStackCard);
}

void GameController::_makeStackCardNewTop(const CardModel& stackCard) {
	int cardId = stackCard.getId();
	bool result = CardMoveService::makeStackCardNewTop(stackCard, _gameModel);
	
	if (result == false) {
		CCLOG("GameController::_makeStackCardNewTop: make new top failed, id=%d", cardId);
		return;
	}

	if (gameView != nullptr) {
		gameView->onStackTopChanged(stackCard);
	}
	CCLOG("GameController::_makeStackCardNewTop: new stack top id=%d", cardId);
}
void GameController::undoLastMove() {
	cocos2d::log("GameController::undoLastMove");
	
	bool canUndo = CardMoveService::undoLastMove(_moveStack, _gameModel);
	if (canUndo == false) {
		cocos2d::log("GameController::undoLastMove: move stack is empty");
		return;
	}

	MoveRecord lastRecord = _moveStack.back();
	_moveStack.pop_back();

	if (gameView != nullptr && _moveStack.empty() == false) {
		CardModel& newTop = const_cast<CardModel&>(_moveStack.back().movedCard);
		gameView->refreshCardViews(lastRecord, newTop);
	}
}
void GameController::addUndoMove(const MoveRecord& moveRecord) {
	_moveStack.push_back(moveRecord);
}

void GameController::startGame(int levelId) {
	_gameModel = GameModelFromLevelGenerator::generateGameModel(levelId);

	CardModel topCard = _gameModel.getStackTopCard();
	if (topCard.getId() >= 0) {
		MoveRecord initRecord(topCard, false);
		_moveStack.push_back(initRecord);
	}

	float centerX = 432.0f;
	_gameModel.updatePlayfieldCoveredBySideAndY(centerX);
	_gameModel.updateStackCoveredByRightMost();

	gameView = GameView::createScene();
	gameView->initWithModel(&_gameModel);

	Director::getInstance()->runWithScene(gameView);
	_bindViewCallbacks();
}
void GameController::_bindViewCallbacks() {
	if (gameView == nullptr) {
		return;
	}

	auto playfieldCallback = [this](int id) {
		this->handlePlayfieldCardClick(id);
	};
	gameView->setPlayfieldCardClickCallback(playfieldCallback);

	auto stackCallback = [this](int id) {
		this->handleStackCardClick(id);
	};
	gameView->setStackCardClickCallback(stackCallback);

	auto undoCallback = [this]() {
		this->undoLastMove();
	};
	gameView->setUndoCallback(undoCallback);
}




