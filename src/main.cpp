#include <Geode/Geode.hpp>
#include <Geode/modify/MenuLayer.hpp>

using namespace geode::prelude;

class MemoryCubeLayer : public CCLayer {
public:
    float m_time = 15.0f; // total 15 seconds
    float m_maxTime = 15.0f;
    int m_score = 0;
    int m_best = 0;
    CCSprite* m_bar = nullptr;
    CCLabelBMFont* m_scoreLabel = nullptr;
    CCLabelBMFont* m_bestLabel = nullptr;
    bool m_gameOver = false;

    static MemoryCubeLayer* create() {
        auto ret = new MemoryCubeLayer();
        if (ret && ret->init()) {
            ret->autorelease();
            return nullptr;
        }
        CC_SAFE_DELETE(ret);
        return nullptr;
    }

    bool init() {
        if (!CCLayer::init()) return false;
        auto winSize = CCDirector::sharedDirector()->getWinSize();

        // Load best score
        m_best = Mod::get()->getSavedValue<int>("best-score", 0);

        auto bg = CCLayerColor::create(ccc4(0, 0, 0, 220));
        this->addChild(bg, -2);

        // Title
        auto title = CCLabelBMFont::create("MEMORY CUBE", "bigFont.fnt");
        title->setPosition({winSize.width / 2, winSize.height - 50});
        title->setScale(0.7f);
        this->addChild(title);

        // --- TIME BAR ---
        // Bar background
        auto barBg = CCSprite::create("GJ_square_001
 