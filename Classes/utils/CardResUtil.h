/**
 * @class CardResUtil
 * @brief 卡牌资源工具类，负责根据卡牌面值和花色生成资源文件路径。
 *        该类仅处理图片路径拼接，无业务逻辑，保持独立性。
 *        用于UI展示、资源加载等场景，一处修改适配资源命名规范。
 */
#pragma once
#include <string>
#include <vector>
#include "models/CardDefs.h"

class CardResUtil {
public:
    /**
     * 获取小号数字图片资源路径
     * @param face 卡牌面值枚举
     * @param suit 卡牌花色枚举（用于判断红黑）
     * @return 小号数字图片路径（红黑牌区分）
     */
    static std::string getSmallNumImage(CardFaceType face, CardSuitType suit);

    /**
     * 获取大号数字图片资源路径
     * @param face 卡牌面值枚举
     * @param suit 卡牌花色枚举（用于判断红黑）
     * @return 大号数字图片路径（红黑牌区分）
     */
    static std::string getBigNumImage(CardFaceType face, CardSuitType suit);

    /**
     * 获取花色图片资源路径
     * @param suit 卡牌花色枚举
     * @return 花色图片路径
     */
    static std::string getSuitImage(CardSuitType suit);

    /**
     * 获取卡牌底图资源路径
     * @return 卡牌底图图片路径
     */
    static std::string getCardBgImage();

private:
    /**
     * @brief 牌面字符串映射（从枚举到"A", "2", ..., "K"）
     */
    static const std::vector<std::string> kFaceStrs;

    /**
     * @brief 花色字符串映射（从枚举到"club", "diamond", "heart", "spade"）
     */
    static const std::vector<std::string> kSuitStrs;
};