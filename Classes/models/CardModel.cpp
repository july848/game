#include "models/CardModel.h"

CardModel::CardModel(
    int id,
    CardFaceType face,
    CardSuitType suit,
    const cocos2d::Vec2& position,
    bool revealed,
    bool covered,
    bool locked
)
    : _id(id)
    , _face(face)
    , _suit(suit)
    , _position(position)
    , _revealed(revealed)
    , _selected(false)
    , _covered(covered)
    , _locked(locked) {
}

int CardModel::getId() const {
    return _id;
}

CardFaceType CardModel::getFace() const {
    return _face;
}

CardSuitType CardModel::getSuit() const {
    return _suit;
}

cocos2d::Vec2 CardModel::getPosition() const {
    return _position;
}

void CardModel::setPosition(const cocos2d::Vec2& position) {
    _position = position;
}

bool CardModel::isRevealed() const {
    return _revealed;
}

void CardModel::setRevealed(bool revealed) {
    _revealed = revealed;
}

bool CardModel::isSelected() const {
    return _selected;
}

void CardModel::setSelected(bool selected) {
    _selected = selected;
}

bool CardModel::isCovered() const {
    return _covered;
}

void CardModel::setCovered(bool covered) {
    _covered = covered;
}

bool CardModel::isLocked() const {
    return _locked;
}

void CardModel::setLocked(bool locked) {
    _locked = locked;
}

bool CardModel::isClickable() const {
    return _revealed && !_covered && !_locked;
}

bool CardModel::canEliminateWith(const CardModel& other) const {
    // 规则：牌面差值为1且双方可点击
    if (!isClickable() || !other.isClickable()) {
        return false;
    }
    int a = static_cast<int>(_face);
    int b = static_cast<int>(other._face);
    return std::abs(a - b) == 1;
}