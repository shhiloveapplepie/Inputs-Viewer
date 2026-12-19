#pragma once
#include "IVBackgroundSprite.hpp"
#include <IVEvent.hpp>
#include <Geode/loader/SettingV3.hpp>
#include <vector>

GEODE_NS_IV_BEGIN

enum class CPSCalculation {
    RealTime,
    PerSecond
};

class PlayerInputNode;

class InputSprite : public BackgroundSprite {
public:
    InputSprite();
    static InputSprite* create(PlayerInputNode* inputNode, PlayerButton button, char const* playerText);
    bool init(PlayerInputNode* inputNode, PlayerButton button, char const* playerText);
public:
    void press(bool pressed, bool updateCounters = true);
    void setHistoryActive(bool active) noexcept { m_historyActive = active; }
    void update(float dt) override;
    void setShowTotalInputs(bool show);
    void setCPSMode(CPSCalculation mode);
    void setShowCPS(bool show);
    void setMinimal(bool minimal);
    void updateButtonAppearance();
    void resetTotalInputs();
    void onSettingChange(SettingEventType type);
public:
    void visit() override;
protected:
    void updateCPSCounter();
    void updateTotalInputsDisplay();
    void updateCPSDisplay();
    void cpsSchedule(float dt);
    void subtractCPS();
    void updateLabelWidth(cocos2d::CCLabelBMFont* font);
    void onTimeWarpChange(float timeScale);
    void clearInputHistory();
protected:
    struct HistoryBar {
        cocos2d::extension::CCScale9Sprite* sprite = nullptr;
        float holdDuration = 0.f;
        float travelDistance = 0.f;
        bool released = false;
    };
    PlayerInputNode* m_inputNode = nullptr;
    std::vector<HistoryBar> m_historyBars;
    cocos2d::extension::CCScale9Sprite* m_activeHistoryBar = nullptr;
    bool m_historyPressed = false;
    bool m_historyActive = true;
    bool m_shouldUpdateTotalInputsDisplay = false;
    bool m_shouldUpdateCPSDisplay = false;
    unsigned m_totalInputs = 0;
    unsigned m_clicksPerSecond = 0;
    unsigned m_displayedCPS = 0;
    CPSCalculation m_currentCPSCalculation;
    float m_textScale = 0.5f;
    float m_timeScale = 1.f;
    cocos2d::CCSprite* m_inputSymbol = nullptr;
    cocos2d::CCLabelBMFont* m_playerText = nullptr;
    cocos2d::CCLabelBMFont* m_totalInputsText = nullptr;
    cocos2d::CCLabelBMFont* m_cpsText = nullptr;
    geode::comm::ListenerHandle m_cpsSettingListener;
    geode::comm::ListenerHandle m_timeWarpListener;
};

GEODE_NS_IV_END