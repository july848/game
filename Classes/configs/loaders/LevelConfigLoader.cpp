#include "configs/loaders/LevelConfigLoader.h"
#include "cocos2d.h"
#include "platform/CCFileUtils.h"
#include "json/document.h"

using namespace cocos2d;

LevelConfig LevelConfigLoader::loadFromJsonFile(const std::string& filePath) {
    LevelConfig levelConfig;
    // 读取文件内容
    std::string fileData = FileUtils::getInstance()->getStringFromFile(filePath);
    rapidjson::Document doc;
    doc.Parse(fileData.c_str());

    // 解析Playfield
    if (doc.HasMember("Playfield") && doc["Playfield"].IsArray()) {
        const auto& playfield = doc["Playfield"];
        for (rapidjson::SizeType i = 0; i < playfield.Size(); i++) {
            const auto& cardJson = playfield[i];
            CardConfigData card;
            card.cardFace = static_cast<CardFaceType>(cardJson["CardFace"].GetInt());
            card.cardSuit = static_cast<CardSuitType>(cardJson["CardSuit"].GetInt());
            card.position.x = cardJson["Position"]["x"].GetFloat();
            card.position.y = cardJson["Position"]["y"].GetFloat();
            levelConfig.playfieldCards.push_back(card);
        }
    }
    // 解析Stack
    if (doc.HasMember("Stack") && doc["Stack"].IsArray()) {
        const auto& stack = doc["Stack"];
        for (rapidjson::SizeType i = 0; i < stack.Size(); i++) {
            const auto& cardJson = stack[i];
            CardConfigData card;
            card.cardFace = static_cast<CardFaceType>(cardJson["CardFace"].GetInt());
            card.cardSuit = static_cast<CardSuitType>(cardJson["CardSuit"].GetInt());
            card.position.x = cardJson["Position"]["x"].GetFloat();
            card.position.y = cardJson["Position"]["y"].GetFloat();
            levelConfig.stackCards.push_back(card);
        }
    }

    return levelConfig;
}