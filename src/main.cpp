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
        auto winSize = CCDirector::sharedDirector()->getWinSize();
        m_best = Mod::get()->getSavedValue<int>("best-score", 0);

        auto bg = CCLayerColor::create(ccc4(0, 0, 0