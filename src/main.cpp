#include <Geode/Geode.hpp>
#include <Geode/modify/MenuLayer.hpp>
using namespace geode::prelude;

class MemoryGameLayer : public CCLayer {
public:
    int m_score = 0;
    std::vector<int> m_sequence;
    std::vector<int> m_playerInput;
    bool m_showing = false;
    CCLabelBMFont* m_scoreLabel = nullptr;
    std::vector<CCMenuItemSpriteExtra*> m_buttons;

    static MemoryGameLayer* create() {
        auto ret = new MemoryGameLayer();
        if (ret->init()) { ret->autorelease(); return ret; }
        delete ret; return nullptr;
    }

    bool init() override {
        if (!CCLayer::init()) return false;
        auto winSize = CCDirector::sharedDirector()->getWinSize();

        auto bg = CCLayerColor::create(ccc4(0, 0, 0, 180));
        this->addChild(bg);

        m_scoreLabel = CCLabelBMFont::create("Score: 0", "bigFont.fnt");
        m_scoreLabel->setPosition({winSize.width / 2, winSize.height - 60});
        this->addChild(m_scoreLabel);

        auto title = CCLabelBMFont::create("Remember the cubes!", "goldFont.fnt");
        title->setPosition({winSize.width / 2, winSize.height - 110});
        this->addChild(title);

        auto menu = CCMenu::create();
        menu->setPosition({0, 0});
        this->addChild(menu);

        ccColor3B colors[4] = {ccc3(255,0,0), ccc3(0,100,255), ccc3(0,255,0), ccc3(255,255,0)};

        for (int i = 0; i < 4; i++) {
            auto spr = CCSprite::create("GJ_button_01.png");
            spr->setColor(colors[i]);
            spr->setScale(1.5f);
            auto btn = CCMenuItemSpriteExtra::create(spr, this, menu_selector(MemoryGameLayer::onCube));
            btn->setTag(i);
            btn->setPosition({winSize.width / 2 - 90 + (i % 2) * 180, winSize.height / 2 + 60 - (i / 2) * 140});
            menu->addChild(btn);
            m_buttons.push_back(btn);
        }

        auto startSpr = ButtonSprite::create("START");
        auto startBtn = CCMenuItemSpriteExtra::create(startSpr, this, menu_selector(MemoryGameLayer::onStart));
        startBtn->setPosition({winSize.width / 2, 80});
        menu->addChild(startBtn);

        auto closeSpr = CCSprite::createWithSpriteFrameName("GJ_closeBtn_001.png");
        auto closeBtn = CCMenuItemSpriteExtra::create(closeSpr, this, menu_selector(MemoryGameLayer::onClose));
        closeBtn->setPosition({winSize.width - 30, winSize.height - 30});
        menu->addChild(closeBtn);

        return true;
    }

    void onStart(CCObject*) {
        if (m_showing) return;
        m_score = 0;
        m_scoreLabel->setString("Score: 0");
        m_sequence.clear();
        addToSequence();
        showSequence();
    }

    void addToSequence() {
        m_sequence.push_back(rand() % 4);
    }

    void showSequence() {
        m_showing = true;
        m_playerInput.clear();
        float delay = 0.5f;
        for (int i = 0; i < (int)m_sequence.size(); i++) {
            auto btn = m_buttons[m_sequence[i]];
            btn->runAction(CCSequence::create(
                CCDelayTime::create(delay),
                CCScaleTo::create(0.2f, 2.0f),
                CCScaleTo::create(0.2f, 1.5f),
                nullptr
            ));
            delay += 0.7f;
        }
        this->runAction(CCSequence::create(
            CCDelayTime::create(delay),
            CCCallFunc::create(this, callfunc_selector(MemoryGameLayer::onShowDone)),
            nullptr
        ));
    }

    void onShowDone() { m_showing = false; }

    void onCube(CCObject* sender) {
        if (m_showing) return;
        if (m_sequence.empty()) return;
        auto btn = static_cast<CCMenuItemSpriteExtra*>(sender);
        int idx = btn->getTag();
        m_playerInput.push_back(idx);

        btn->runAction(CCSequence::create(CCScaleTo::create(0.1f, 1.8f), CCScaleTo::create(0.1f, 1.5f), nullptr));

        int pos = (int)m_playerInput.size() - 1;
        if (m_playerInput[pos] != m_sequence[pos]) {
            FLAlertLayer::create("You lost!", fmt::format("Your score: {}", m_score).c_str(), "OK")->show();
            m_sequence.clear();
            m_score = 0;
            m_scoreLabel->setString("Score: 0");
            return;
        }
        if (m_playerInput.size() == m_sequence.size()) {
            m_score++;
            m_scoreLabel->setString(fmt::format("Score: {}", m_score).c_str());
            addToSequence();
            this->runAction(CCSequence::create(CCDelayTime::create(0.8f), CCCallFunc::create(this, callfunc_selector(MemoryGameLayer::showSequence)), nullptr));
        }
    }

    void onClose(CCObject*) { this->removeFromParent(); }
};

class $modify(MyMenuLayer, MenuLayer) {
    bool init() override {
        if (!MenuLayer::init()) return false;
        auto winSize = CCDirector::sharedDirector()->getWinSize();
        auto spr = ButtonSprite::create("GAME");
        auto btn = CCMenuItemSpriteExtra::create(spr, this, menu_selector(MyMenuLayer::onGame));
        btn->setPosition({winSize.width - 80, 80});
        if (auto menu = this->getChildByID("right-side-menu")) {
            menu->addChild(btn);
        }
        return true;
    }
    void onGame(CCObject*) {
        auto layer = MemoryGameLayer::create();
        CCDirector::sharedDirector()->getRunningScene()->addChild(layer, 100);
    }
};
