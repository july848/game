#include "models/GameModel.h"
#include "cocos2d.h"

using namespace cocos2d;

GameModel::GameModel()
    : _playfieldCards()
    , _stackCards()
    , _stackTopCard(-1, CardFaceType::CFT_ACE, CardSuitType::CST_SPADES, Vec2()) {
}
void GameModel::reset(
    const std::vector<CardModel>& playfieldCards,
    const std::vector<CardModel>& stackCards,
    const CardModel& stackTopCard
) {
    _playfieldCards = playfieldCards;
    _stackCards = stackCards;
    _stackTopCard = stackTopCard;
}

const std::vector<CardModel>& GameModel::getPlayfieldCards() const {
    return _playfieldCards;
}

const std::vector<CardModel>& GameModel::getStackCards() const {
    return _stackCards;
}

const CardModel& GameModel::getStackTopCard() const {
    return _stackTopCard;
}

bool GameModel::removePlayfieldCard(int cardId) {
    auto it = _playfieldCards.begin();
    const auto end = _playfieldCards.end();
    
    while (it != end) {
        if (it->getId() == cardId) {
            _playfieldCards.erase(it);
            return true;
        }
        ++it;
    }
    return false;
}

void GameModel::setStackTopCard(const CardModel& newCard) {
    _stackTopCard = newCard;
}





CardModel GameModel::popStackCard() {
    if (_stackCards.empty()) {
        return CardModel(
            -1,
            CardFaceType::CFT_ACE,
            CardSuitType::CST_CLUBS,
            Vec2(),
            true,
            false,
            false
        );
    }

    CardModel top = _stackCards.back();
    _stackCards.pop_back();
    return top;
}

CardModel* GameModel::findPlayfieldCard(int cardId) {
    for (auto& card : _playfieldCards) {
        if (card.getId() == cardId) {
            return &card;
        }
    }
    return nullptr;
}

CardModel* GameModel::findStackCard(int cardId) {
    for (auto& card : _stackCards) {
        if (card.getId() == cardId) {
            return &card;
        }
    }
    return nullptr;
}

bool GameModel::removeStackCard(int cardId) {
    auto it = _stackCards.begin();
    const auto end = _stackCards.end();
    
    while (it != end) {
        if (it->getId() == cardId) {
            _stackCards.erase(it);
            return true;
        }
        ++it;
    }
    return false;
}
void GameModel::updatePlayfieldCoveredBySideAndY(float splitX) {
    for (auto& card : _playfieldCards) {
        card.setCovered(false);
    }

    std::vector<CardModel*> leftCards;
    std::vector<CardModel*> rightCards;

    for (auto& card : _playfieldCards) {
        float cardX = card.getPosition().x;
        if (cardX < splitX) {
            leftCards.push_back(&card);
        } else {
            rightCards.push_back(&card);
        }
    }

    auto processSide = [](std::vector<CardModel*>& cards) {
        if (cards.empty()) {
            return;
        }

        CardModel* topCard = cards[0];
        for (size_t i = 1; i < cards.size(); ++i) {
            float topY = topCard->getPosition().y;
            float cardY = cards[i]->getPosition().y;
            if (cardY < topY) {
                topCard = cards[i];
            }
        }

        for (CardModel* c : cards) {
            c->setCovered(true);
        }
        topCard->setCovered(false);
    };

    processSide(leftCards);
    processSide(rightCards);
}
void GameModel::updateStackCoveredByRightMost() {
    if (_stackCards.empty()) {
        return;
    }

    for (auto& card : _stackCards) {
        card.setCovered(true);
    }

    CardModel* rightCard = &_stackCards[0];
    float maxX = rightCard->getPosition().x;
    
    for (size_t i = 1; i < _stackCards.size(); ++i) {
        float cardX = _stackCards[i].getPosition().x;
        if (cardX > maxX) {
            maxX = cardX;
            rightCard = &_stackCards[i];
        }
    }

    rightCard->setCovered(false);
}

void GameModel::insertStackCard(const CardModel& card) {
	_stackCards.push_back(card);
}

void GameModel::insertPlayfieldCard(const CardModel& card) {
	_playfieldCards.push_back(card);
}


void GameModel::setStackTopCardModel(const CardModel& card) {
	_stackTopCard = card;
}