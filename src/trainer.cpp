#include <Geode/Geode.hpp>
#include <Geode/modify/MenuLayer.hpp>
#include <Geode/modify/PlayLayer.hpp>
#include <Geode/ui/Notification.hpp>
#include <Geode/ui/Popup.hpp>

#include <algorithm>
#include <array>

using namespace geode::prelude;

namespace {

constexpr std::array<char const*, 8> GAME_MODES = {
    "Cube", "Ship", "Ball", "UFO", "Wave", "Robot", "Spider", "Swing"
};

struct TrainerSession {
    int selectedMode = 0;
    int health = 5;
    bool waitingForLevel = false;
    bool active = false;
    bool failed = false;
    bool completed = false;
    bool focusSeen = false;
    float focusPercent = 0.f;
};

TrainerSession& session() {
    static TrainerSession value;
    return value;
}

int scoreForHealth(int health) {
    constexpr std::array<int, 6> SCORE_BY_HEALTH = {0, 10, 30, 50, 80, 100};
    return SCORE_BY_HEALTH[std::clamp(health, 0, 5)];
}

int practiceRewardForScore(int score) {
    if (score == 100) return 200;
    if (score >= 70 && score <= 80) return 85;
    if (score == 50) return 35;
    if (score >= 10 && score <= 30) return 20;
    return 0;
}

bool isSelectedMode(PlayerObject* player, int mode) {
    if (!player) {
        return false;
    }

    switch (mode) {
        case 0:
            return !player->m_isShip && !player->m_isBall && !player->m_isBird &&
                !player->m_isDart && !player->m_isRobot && !player->m_isSpider &&
                !player->m_isSwing;
        case 1: return player->m_isShip;
        case 2: return player->m_isBall;
        case 3: return player->m_isBird;
        case 4: return player->m_isDart;
        case 5: return player->m_isRobot;
        case 6: return player->m_isSpider;
        case 7: return player->m_isSwing;
        default: return false;
    }
}

class TrainerPopup : public Popup {
protected:
    CCLabelBMFont* m_selectedLabel = nullptr;

    bool init() override {
        if (!Popup::init(360.f, 320.f)) {
            return false;
        }

        this->setTitle("Gamemode Trainer");

        m_selectedLabel = CCLabelBMFont::create("", "bigFont.fnt");
        m_selectedLabel->setScale(.45f);
        m_mainLayer->addChildAtPosition(
            m_selectedLabel, Anchor::Center, ccp(0.f, -75.f)
        );
        this->updateSelectedLabel();

        for (size_t i = 0; i < GAME_MODES.size(); ++i) {
            auto sprite = ButtonSprite::create(
                GAME_MODES[i], "bigFont.fnt", "GJ_button_05.png", .65f
            );
            auto button = CCMenuItemSpriteExtra::create(
                sprite, this, menu_selector(TrainerPopup::onSelectMode)
            );
            button->setTag(static_cast<int>(i));

            auto const column = static_cast<int>(i % 3);
            auto const row = static_cast<int>(i / 3);
            auto const x = (column - 1) * 112.f;
            auto const y = 72.f - row * 48.f;
            m_buttonMenu->addChildAtPosition(
                button, Anchor::Center, ccp(x, y)
            );
        }

        auto startSprite = ButtonSprite::create(
            "Start Practice", "bigFont.fnt", "GJ_button_01.png", .7f
        );
        auto startButton = CCMenuItemSpriteExtra::create(
            startSprite, this, menu_selector(TrainerPopup::onStartPractice)
        );
        m_buttonMenu->addChildAtPosition(
            startButton, Anchor::Center, ccp(0.f, -112.f)
        );

        return true;
    }

    void updateSelectedLabel() {
        m_selectedLabel->setString(
            fmt::format("Selected mode: {}", GAME_MODES[session().selectedMode]).c_str()
        );
    }

    void onSelectMode(CCObject* sender) {
        auto const index = static_cast<CCNode*>(sender)->getTag();
        if (index < 0 || index >= static_cast<int>(GAME_MODES.size())) {
            return;
        }

        session().selectedMode = index;
        this->updateSelectedLabel();
    }

    void onStartPractice(CCObject*) {
        auto& state = session();
        state.health = 5;
        state.waitingForLevel = true;
        state.active = false;
        state.failed = false;
        state.completed = false;
        state.focusSeen = false;
        state.focusPercent = 0.f;

        this->onClose(nullptr);
        Notification::create(
            "Trainer ready! Choose and start a Geometry Dash level.",
            NotificationIcon::Info,
            NOTIFICATION_LONG_TIME
        )->show();
    }

public:
    static TrainerPopup* create() {
        auto ret = new TrainerPopup();
        if (ret->init()) {
            ret->autorelease();
            return ret;
        }
        delete ret;
        return nullptr;
    }
};

} // namespace

class $modify(GamemodeTrainerMenuLayer, MenuLayer) {
    bool init() {
        if (!MenuLayer::init()) {
            return false;
        }

        auto menu = this->getChildByID("main-menu");
        if (!menu) {
            log::warn("Could not find the main menu to add the trainer button");
            return true;
        }

        auto sprite = ButtonSprite::create(
            "Trainer", "bigFont.fnt", "GJ_button_05.png", .7f
        );
        auto button = CCMenuItemSpriteExtra::create(
            sprite, this, menu_selector(GamemodeTrainerMenuLayer::onTrainer)
        );
        button->setID("gamemode-trainer-button"_spr);
        menu->addChild(button);
        menu->updateLayout();
        return true;
    }

    void onTrainer(CCObject*) {
        TrainerPopup::create()->show();
    }
};

class $modify(GamemodeTrainerPlayLayer, PlayLayer) {
    struct Fields {
        CCLabelBMFont* hud = nullptr;
        bool deathCounted = false;
    };

    bool init(GJGameLevel* level, bool dontCreateObjects) {
        if (!PlayLayer::init(level, dontCreateObjects)) {
            return false;
        }

        auto& state = session();
        if (state.waitingForLevel) {
            state.waitingForLevel = false;
            state.active = true;
            state.failed = false;
            state.completed = false;
            state.health = 5;
            state.focusSeen = false;
            state.focusPercent = 0.f;
            m_fields->deathCounted = false;

            m_fields->hud = CCLabelBMFont::create("", "bigFont.fnt");
            m_fields->hud->setAnchorPoint(ccp(1.f, 1.f));
            m_fields->hud->setScale(.42f);
            auto const winSize = CCDirector::sharedDirector()->getWinSize();
            m_fields->hud->setPosition(ccp(winSize.width - 18.f, winSize.height - 18.f));
            this->addChild(m_fields->hud, 10000);
        }

        return true;
    }

    void postUpdate(float dt) {
        PlayLayer::postUpdate(dt);

        auto& state = session();
        if (!m_fields->hud || (!state.active && !state.failed && !state.completed)) {
            return;
        }

        auto const percent = std::clamp(this->getCurrentPercent(), 0.f, 100.f);
        auto const inFocusMode =
            isSelectedMode(m_player1, state.selectedMode) ||
            isSelectedMode(m_player2, state.selectedMode);
        if (state.active && inFocusMode) {
            state.focusSeen = true;
            state.focusPercent = std::max(state.focusPercent, percent);
        }
        auto const score = state.failed ? 0 : scoreForHealth(state.health);
        auto const status = state.failed
            ? "FAILED - restart trainer to try again"
            : state.completed
                ? "LEVEL COMPLETE"
                : fmt::format("Health: {}/5", state.health);
        m_fields->hud->setString(fmt::format(
            "TRAINER: {}  |  Level: {:.0f}%\nMode progress: {:.0f}%  |  {}  |  Points: {}",
            GAME_MODES[state.selectedMode], percent, state.focusPercent, status, score
        ).c_str());
    }

    void destroyPlayer(PlayerObject* player, GameObject* object) {
        auto& state = session();
        if (state.active && !state.completed && !m_fields->deathCounted) {
            m_fields->deathCounted = true;
            state.health = std::max(0, state.health - 1);
            if (state.health == 0) {
                state.failed = true;
                state.active = false;
                Notification::create(
                    "Trainer failed. No practice reward; select Trainer again to retry.",
                    NotificationIcon::Error,
                    NOTIFICATION_LONG_TIME
                )->show();
            }
        }

        PlayLayer::destroyPlayer(player, object);
    }

    void resetLevel() {
        m_fields->deathCounted = false;
        PlayLayer::resetLevel();
    }

    void levelComplete() {
        auto& state = session();
        bool showResult = state.active && !state.completed && !state.failed;
        int score = 0;
        int reward = 0;
        bool practicedMode = false;

        if (showResult) {
            practicedMode = state.focusSeen;
            if (practicedMode) {
                score = scoreForHealth(state.health);
                reward = practiceRewardForScore(score);
            }
            state.active = false;
            state.completed = true;
        }

        PlayLayer::levelComplete();

        if (showResult) {
            auto const message = practicedMode
                ? fmt::format(
                    "Practice complete! Score: {}. Trainer points: {} (not Geometry Dash orbs).",
                    score, reward
                )
                : fmt::format(
                    "Level complete, but you did not reach {}. No trainer points awarded.",
                    GAME_MODES[state.selectedMode]
                );
            Notification::create(
                message,
                practicedMode ? NotificationIcon::Success : NotificationIcon::Info,
                NOTIFICATION_LONG_TIME
            )->show();
        }
    }

    void onExit() {
        PlayLayer::onExit();

        auto& state = session();
        if (!state.completed) {
            state.active = false;
            state.waitingForLevel = false;
            state.failed = false;
            state.health = 5;
        }
    }
};
