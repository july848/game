#include "views/GameView.h"

#include "configs/loaders/LevelConfigLoader.h"
#include "views/CardView.h"
#include "cocos2d.h"

USING_NS_CC;





namespace {
    const cocos2d::Vec2 kStackTopPosition = cocos2d::Vec2(
        535.0f,   // 向中间移动
        235.0f    //底牌区位置（向下移动15像素）
    );
}

const float GameView::kCardScale = 3.6f;  // 4.5 * 0.8

GameView* GameView::createScene() {
	auto scene = GameView::create();
	return scene;
}

bool GameView::init() {
	if (!Scene::init()) {
		return false;
	}
	return true;
}



void GameView::_createPlayfieldViews() {
	std::vector<CardModel> cards = _gameModel->getPlayfieldCards();
	size_t count = cards.size();
	
	for (size_t i = 0; i < count; ++i) {
		const CardModel& model = cards[i];
		int id = model.getId();
		CardFaceType face = model.getFace();
		CardSuitType suit = model.getSuit();
		cocos2d::Vec2 pos = model.getPosition();
		
		CardView* cardView = CardView::create(id, face, suit, pos);
		cardView->setScale(kCardScale);
		_playfieldViews[id] = cardView;

		std::function<void(int)> clickHandler = [this](int id) {
			cocos2d::log("playfield card clicked, id=%d", id);
			if (_onPlayfieldCardClicked) {
				_onPlayfieldCardClicked(id);
			}
		};
		cardView->setClickCallback(clickHandler);
		this->addChild(cardView, 1);
	}
}

void GameView::_createStackViews() {
	std::vector<CardModel> cards = _gameModel->getStackCards();
	
	for (size_t idx = 0; idx < cards.size(); ++idx) {
		CardModel model = cards[idx];
		int id = model.getId();
		
		CardView* view = CardView::create(
			id,
			model.getFace(),
			model.getSuit(),
			model.getPosition()
		);
		view->setScale(kCardScale);
		_stackViews[id] = view;

		std::function<void(int)> handler = [this](int id) {
			cocos2d::log("stack card clicked, id=%d", id);
			if (_onStackCardClicked) {
				_onStackCardClicked(id);
			}
		};
		view->setClickCallback(handler);
		this->addChild(view, 1);
	}
}

void GameView::_createStackTopView() {
	CardModel topCard = _gameModel->getStackTopCard();
	int id = topCard.getId();
	CardFaceType face = topCard.getFace();
	CardSuitType suit = topCard.getSuit();

	_stackTopView = CardView::create(id, face, suit, kStackTopPosition);
	_stackTopView->setScale(kCardScale);
	_stackTopView->setCardModel(&topCard);
	this->addChild(_stackTopView, 2);
}





void GameView::_initBackground() {

	const float kPlayfieldWidth = 864.0f;   // 1080 * 0.8
	const float kPlayfieldHeight = 1200.0f; // 1500 * 0.8
	const float kStackAreaHeight = 464.0f;  // 580 * 0.8
	// 如果你的设计分辨率就是 864 x (1200+464)，可以直接用下面的 size
	const float sceneWidth = kPlayfieldWidth;
	const float sceneHeight = kPlayfieldHeight + kStackAreaHeight;

	// 主牌区背景（棕色）
	cocos2d::LayerColor* playfieldBg = cocos2d::LayerColor::create(
		cocos2d::Color4B(185, 130, 70, 255),   // 棕色
		kPlayfieldWidth,
		kPlayfieldHeight
	);
	playfieldBg->setIgnoreAnchorPointForPosition(true);
	playfieldBg->setAnchorPoint(cocos2d::Vec2::ZERO);
	playfieldBg->setPosition(0.0f, kStackAreaHeight);   // 堆牌区上面开始
	this->addChild(playfieldBg, 0);

	// 堆牌区背景（紫色）
	cocos2d::LayerColor* stackBg = cocos2d::LayerColor::create(
		cocos2d::Color4B(150, 0, 150, 255),    // 紫色
		kPlayfieldWidth,
		kStackAreaHeight
	);
	stackBg->setIgnoreAnchorPointForPosition(true);
	stackBg->setAnchorPoint(cocos2d::Vec2::ZERO);
	stackBg->setPosition(0.0f, 0.0f);
	this->addChild(stackBg, 0);

}

void GameView::_runMoveToAnimation(cocos2d::Node* targetNode,
	const cocos2d::Vec2& targetPos,
	float duration) {
	if (!targetNode) return;

	auto move = cocos2d::MoveTo::create(duration, targetPos);
	auto ease = cocos2d::EaseSineInOut::create(move);
	targetNode->runAction(ease);
}


void GameView::onPlayfieldCardRemoved(int cardId) {
	auto it = _playfieldViews.find(cardId);
	if (it == _playfieldViews.end()) {
		cocos2d::log("GameView::_onPlayfieldCardRemoved: view not found, id=%d", cardId);
		return;
	}

	CardView* cardView = it->second;
	_playfieldViews.erase(it);

	if (cardView == nullptr) {
		return;
	}

	if (_stackTopView != nullptr) {
		_stackTopView->removeFromParent();
		_stackTopView = nullptr;
	}

	_stackTopView = cardView;
	float animTime = 0.25f;
	_runMoveToAnimation(_stackTopView, kStackTopPosition, animTime);
}
void GameView::onStackTopChanged(const CardModel& newTop) {
	cocos2d::log("GameView::_onStackTopChanged newTop id=%d", newTop.getId());

	// 1. 在堆牌视图映射中找到这张牌对应的视图
	CardView* fromStackView = nullptr;
	auto it = _stackViews.find(newTop.getId());
	if (it != _stackViews.end()) {
		fromStackView = it->second;
		_stackViews.erase(it);   // 逻辑上它从堆中移除
	}

	// 2. 删掉旧底牌视图
	if (_stackTopView) {
		_stackTopView->removeFromParent();
		_stackTopView = nullptr;
	}

	// 3. 复用原来的堆牌视图，作为新的底牌视图
	if (fromStackView) {
		_stackTopView = fromStackView;


		const float kAnimationDuration = 0.25f;
		_runMoveToAnimation(_stackTopView, kStackTopPosition, kAnimationDuration);
	}
	else {
		// 如果因为某种原因没找到堆牌视图，就退回到“创建一个新的底牌视图”的方案
		cocos2d::log("GameView::_onStackTopChanged: stack view not found, id=%d", newTop.getId());

		_stackTopView = CardView::create(
			newTop.getId(),
			newTop.getFace(),
			newTop.getSuit(),
			newTop.getPosition()
		);
		_stackTopView->setScale(kCardScale);
		_stackTopView->setCardModel(&newTop);
		this->addChild(_stackTopView, 2);

		const float kAnimationDuration = 0.25f;
		_runMoveToAnimation(_stackTopView, kStackTopPosition, kAnimationDuration);
	}
}
void GameView::_createUndoButton() {
	using namespace cocos2d;

	// 文本标签，“回退”

	//"D:\CocosProjects\game1\Resources\fonts\msyh\msyh.ttf"
	auto label = cocos2d::Label::createWithTTF("回退", "fonts/msyh/msyh.ttf", 45);
	label->setTextColor(Color4B::WHITE);

	auto menuItem = cocos2d::MenuItemLabel::create(label, [this](cocos2d::Ref*) {
		CCLOG("Undo button clicked");
		if (_onUndoClicked) {
			_onUndoClicked();   // 不直接依赖 GameController，只调回调
		}
		});

	// 放在紫色区域右侧，Y 位置按你底牌区来调
	const auto winSize = Director::getInstance()->getVisibleSize();
	// 假设紫色区高度大概是 500，这里示意放到紫色区域中间偏右
	float undoY = 185.0f;          // 相对紫色区域底部的高度（向下移动50像素）
	float undoX = winSize.width - 110.0f;  // 靠右一点

	menuItem->setPosition(Vec2(undoX, undoY));

	auto menu = Menu::create(menuItem, nullptr);
	menu->setPosition(Vec2::ZERO); // 用绝对坐标
	this->addChild(menu, 10);      // z 比牌大，确保不被挡住
}



void GameView::refreshCardViews(MoveRecord moveRecord, CardModel& newTopModel) {
	const CardModel& moved = moveRecord.movedCard;
	int movedId = moved.getId();

	// ------------------------
	// 1. 把当前底牌视图（就是 moved）平移回原来的区域
	// ------------------------

	CardView* movedView = _stackTopView;

	// _stackTopView 就是 moved 这张牌，

	if (movedView) {
		// 从底牌位置飞回它在 Model 里的原始位置
		const cocos2d::Vec2 targetPos = moved.getPosition();
		const float kAnimationDuration = 0.25f;
		_runMoveToAnimation(movedView, targetPos, kAnimationDuration);

		// 放回对应的视图映射
		if (moveRecord.fromPlayfield) {
			movedView->setClickCallback([this](int cardId) {
				cocos2d::log("playfield card clicked, id=%d", cardId);
				if (_onPlayfieldCardClicked) {
					_onPlayfieldCardClicked(cardId);   //
				}
				});
			_playfieldViews[movedId] = movedView;
		}
		else {
			movedView->setClickCallback([this](int cardId) {
				cocos2d::log("stack card clicked, id=%d", cardId);
				if (_onStackCardClicked) {
					_onStackCardClicked(cardId);
				}
				});
			_stackViews[movedId] = movedView;
		}
	}

	_stackTopView = nullptr;

	// ------------------------
	// 2. 为 newTopModel 创建一个新的底牌视图
	// ------------------------

	// 撤销后如果没有新的底牌，可以约定 id < 0 表示“空”，就不创建
	if (newTopModel.getId() >= 0) {
		_stackTopView = CardView::create(
			newTopModel.getId(),
			newTopModel.getFace(),
			newTopModel.getSuit(),
			kStackTopPosition
		);
		_stackTopView->setScale(kCardScale);
		_stackTopView->setCardModel(&newTopModel);

		this->addChild(_stackTopView, 2);
	}
}

// 新增：实现抖动动画

//1
void GameView::shakeCard(int cardId) {
	auto it = _playfieldViews.find(cardId);
	if (it == _playfieldViews.end()) {it = _stackViews.find(cardId);
	}
	CardView* view = it->second;
	if (!view) return;

	// 简单“左右抖动”动画：位移+回到原位，重复一次
	const float kShakeDistance = 12.0f;   // 抖动距离
	const float kShakeDuration = 0.04f;   // 每段持续
	const cocos2d::Vec2 currentPos = view->getPosition();

	auto seq = cocos2d::Sequence::create(
		cocos2d::MoveTo::create(kShakeDuration, currentPos + cocos2d::Vec2(kShakeDistance, 0)),
		cocos2d::MoveTo::create(kShakeDuration, currentPos + cocos2d::Vec2(-kShakeDistance, 0)),
		cocos2d::MoveTo::create(kShakeDuration, currentPos + cocos2d::Vec2(kShakeDistance * 0.6f, 0)),
		cocos2d::MoveTo::create(kShakeDuration, currentPos + cocos2d::Vec2(-kShakeDistance * 0.6f, 0)),
		cocos2d::MoveTo::create(kShakeDuration, currentPos),
		nullptr);
	view->runAction(seq);
}

void GameView::initWithModel(const GameModel* gameModel) {


	_gameModel = gameModel;
	_initBackground();
	_createPlayfieldViews();
	_createStackViews();
	_createStackTopView();
	_createUndoButton();
}


