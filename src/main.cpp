#include <Geode/Geode.hpp>
#include <Geode/modify/MenuLayer.hpp>
using namespace geode::prelude;

class MemoryCubeLayer : public CCLayer {
public:
    float m_time = 15.0f;
    float m_maxTime = 15.0f;
    int m_score = 0;
    int m_best = 0;
    CCLayerColor* m_bar = nullptr;
    CCLabelBMFont* m_scoreLabel = nullptr;
    CCLabelBMFont* m_bestLabel = nullptr;
    bool m_gameOver = false;

    static MemoryCubeLayer* create() {
        auto ret = new MemoryCubeLayer();
        if (ret && ret->init()) {
            ret->autorelease();
            return ret;
        }
        CC_SAFE_DELETE(ret);
        return nullptr;
    }

    bool init() {
        if (!CCLayer::init()) return false;
        auto win = CCDirector::sharedDirector();
        auto winSize = win->getWinSize();
        m_best = Mod::get()->getSavedValue<int>(
            "best-score", 0
        );

        auto bg = CCLayerColor::create(
            ccc4(0, 0, 0, 220)
        );
        this->addChild(bg, -2);

        auto title = CCLabelBMFont::create(
            "MEMORY CUBE", "bigFont.fnt"
        );
        title->setPosition({
            winSize.width / 2,
            winSize.height - 50
        });
        title->setScale(0.7f);
        this->addChild(title);

        auto barBg = CCLayerColor::create(
            ccc4(0, 0, 0, 150)
        );
        barBg->setContentSize({300, 20});
        barBg->setPosition({
            winSize.width / 2 - 150,
            winSize.height - 120
        });
        this->addChild(barBg);

        m_bar = CCLayerColor::create(
            ccc4(0, 255, 0, 255)
        );
        m_bar->setContentSize({300, 20});
        m_bar->setPosition({
            winSize.width / 2 - 150,
            winSize.height - 120
       