#pragma once

#include "CardModel.h"

struct MoveRecord {
    CardModel movedCard;      // 这一步被移动到底牌的牌
    bool fromPlayfield;       // true: 来自主牌；false: 来自堆牌
    
    MoveRecord() = delete;    // 禁止默认构造
    
    MoveRecord(const CardModel& card, bool fromPlayfield)
        : movedCard(card), fromPlayfield(fromPlayfield) {}
};