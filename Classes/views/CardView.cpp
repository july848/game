#include "views/CardView.h"
#include "utils/CardResUtil.h"

USING_NS_CC;

CardView* CardView::create(int cardId, CardFaceType face, CardSuitType suit, const Vec2& pos) {
    CardView* node = new (std::nothrow) CardView();
    if (node && node->init()) {
        node->_cardId = cardId;
        node->_cardFace = face;
        node->_cardSuit = suit;
        node->setPosition(pos);
        node->_composeCardElements();
        node->autorelease();
        return node;
    }
    CC_SAFE_DELETE(node);
    return nullptr;
}

bool CardView::init() {
    if (!Node::init()) {
        return false;
    }

    // 让点击区域覆盖整张牌：在 _composeCardElements 里会设置 contentSize，这里先不动

    // 注册单点触摸监听
    auto listener = EventListenerTouchOneByOne::create();
    listener->setSwallowTouches(true);

    listener->onTouchBegan = [this](Touch* touch, Event* event) {
        // 把触摸点转换到以节点锚点为原点的坐标系
        Vec2 locationInNode = this->convertToNodeSpaceAR(touch->getLocation());
        Size size = this->getContentSize();

        // 以 (0,0) 为中心，左右各 size.width/2，上下各 size.height/2
        Rect rect(
            -size.width * 0.5f,
            -size.height * 0.5f,
            size.width,
            size.height
        );

        return rect.containsPoint(locationInNode);
        };
    listener->onTouchEnded = [this](Touch* touch, Event* event) {
        if (_clickCallback) {
            _clickCallback(_cardId);
        }
        };

    _eventDispatcher->addEventListenerWithSceneGraphPriority(listener, this);

    return true;
}
void CardView::setClickCallback(const std::function<void(int)>& callback) {
    _clickCallback = callback;
}

void CardView::setCardModel(const CardModel* cardModel) {
    _cardModel = cardModel;
}


void CardView::_composeCardElements() {
    // 卡牌底图
    _bgSprite = Sprite::create(CardResUtil::getCardBgImage());
    _bgSprite->setAnchorPoint(Vec2(0.5, 0.5));
    _bgSprite->setPosition(Vec2::ZERO);
    this->addChild(_bgSprite);

    // 大号数字（需face和suit判断红/黑）
    _bigNumSprite = Sprite::create(CardResUtil::getBigNumImage(_cardFace, _cardSuit));
    _bigNumSprite->setAnchorPoint(Vec2(0.5, 0.5));
    // 默认居中略微偏下，实际视觉可微调
    _bigNumSprite->setPosition(Vec2(0, -5));  // 先向上15像素，再向下10像素
    this->addChild(_bigNumSprite);
   
    if (!_bgSprite) CCLOG("卡牌底图加载失败: %s", CardResUtil::getCardBgImage().c_str());
    else CCLOG("卡牌底图加载成功: %s", CardResUtil::getCardBgImage().c_str());

    std::string smallNumPath = CardResUtil::getSmallNumImage(_cardFace, _cardSuit);
    _smallNumSprite = Sprite::create(smallNumPath);
    _smallNumSprite->setAnchorPoint(Vec2(0, 1));
    
    float bgWidth = _bgSprite->getContentSize().width;
    float bgHeight = _bgSprite->getContentSize().height;
    float smallNumX = -bgWidth * 0.5f + 6.0f;
    float smallNumY = bgHeight * 0.5f - 3.0f;
    _smallNumSprite->setPosition(Vec2(smallNumX, smallNumY));
    this->addChild(_smallNumSprite);

    std::string suitPath = CardResUtil::getSuitImage(_cardSuit);
    _suitSprite = Sprite::create(suitPath);
    _suitSprite->setAnchorPoint(Vec2(0, 1));
    
    float suitX = _smallNumSprite->getPositionX() + _smallNumSprite->getContentSize().width + 12.0f;
    float suitY = _smallNumSprite->getPositionY();
    _suitSprite->setPosition(Vec2(suitX, suitY));
    this->addChild(_suitSprite);



    this->setContentSize(_bgSprite->getContentSize());
}
