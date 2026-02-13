#include "utils/CardResUtil.h"

/**
 * 牌面字符串列表，严格与CardFaceType枚举顺序对应
 */
const std::vector<std::string> CardResUtil::kFaceStrs = {
    "A", "2", "3", "4", "5", "6", "7", "8", "9", "10", "J", "Q", "K"
};

/**
 * 花色字符串列表，严格与CardSuitType枚举顺序对应
 */
const std::vector<std::string> CardResUtil::kSuitStrs = {
    "club", "diamond", "heart", "spade"
};

std::string CardResUtil::getSmallNumImage(CardFaceType face, CardSuitType suit) {
    // 小号数字图片全部黑色，
    if (face < CFT_ACE || face > CFT_KING)
        return "";
    bool isRed = (suit == CST_HEARTS || suit == CST_DIAMONDS);
    std::string prefix = isRed ? "small_red_" : "small_black_";
    return "Cards/number/"+prefix + kFaceStrs[face] + ".png";
}

std::string CardResUtil::getBigNumImage(CardFaceType face, CardSuitType suit) {
    // 红色花色：HEARTS、DIAMONDS，图片前缀 big_red_，其它 big_black_
    if (face < CFT_ACE || face > CFT_KING)
        return "big_black_N.png";
    bool isRed = (suit == CST_HEARTS || suit == CST_DIAMONDS);
    std::string prefix = isRed ? "big_red_" : "big_black_";
    return "Cards/number/" + prefix + kFaceStrs[face] + ".png";

}

std::string CardResUtil::getSuitImage(CardSuitType suit) {
    if (suit < CST_CLUBS || suit > CST_SPADES)
        return "";
    // 拼接资源路径，如 Cards/suits/club.png
    return "Cards/suits/" + kSuitStrs[suit] + ".png";
}

std::string CardResUtil::getCardBgImage() {
    // 默认卡牌底图。扩展皮肤时可参数化
    return "Cards/card_general.png";
}