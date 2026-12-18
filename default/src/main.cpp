#include <Geode/Geode.hpp>
#include <Geode/modify/GJGarageLayer.hpp>
#include <Geode/ui/Popup.hpp>
#include <Geode/ui/BasedButtonSprite.hpp>

using namespace geode::prelude;

struct IconPreset {
    std::string name;
    int cube, ship, ball, ufo, wave, robot, spider, swing, jetpack;
    int color1, color2, color3;
    bool glow;
    int streak, shipFire, death;
};

template <>
struct matjson::Serialize<IconPreset> {
    static Result<IconPreset> fromJson(matjson::Value const& value) {
        IconPreset p;
        p.name = value["name"].asString().unwrapOr("Preset");
        p.cube = value["cube"].asInt().unwrapOr(1);
        p.ship = value["ship"].asInt().unwrapOr(1);
        p.ball = value["ball"].asInt().unwrapOr(1);
        p.ufo = value["ufo"].asInt().unwrapOr(1);
        p.wave = value["wave"].asInt().unwrapOr(1);
        p.robot = value["robot"].asInt().unwrapOr(1);
        p.spider = value["spider"].asInt().unwrapOr(1);
        p.swing = value["swing"].asInt().unwrapOr(1);
        p.jetpack = value["jetpack"].asInt().unwrapOr(1);
        p.color1 = value["color1"].asInt().unwrapOr(0);
        p.color2 = value["color2"].asInt().unwrapOr(3);
        p.color3 = value["color3"].asInt().unwrapOr(0);
        p.glow = value["glow"].asBool().unwrapOr(false);
        p.streak = value["streak"].asInt().unwrapOr(1);
        p.shipFire = value["shipFire"].asInt().unwrapOr(1);
        p.death = value["death"].asInt().unwrapOr(1);
        return Ok(p);
    }

    static matjson::Value toJson(IconPreset const& p) {
        return matjson::makeObject({
            {"name", p.name},
            {"cube", p.cube}, {"ship", p.ship}, {"ball", p.ball},
            {"ufo", p.ufo}, {"wave", p.wave}, {"robot", p.robot},
            {"spider", p.spider}, {"swing", p.swing}, {"jetpack", p.jetpack},
            {"color1", p.color1}, {"color2", p.color2}, {"color3", p.color3},
            {"glow", p.glow}, {"streak", p.streak},
            {"shipFire", p.shipFire}, {"death", p.death}
        });
    }
};

class PresetsPopup : public geode::Popup {
protected:
    GJGarageLayer* m_garage = nullptr;
    CCMenu* m_listMenu = nullptr;

    bool init(GJGarageLayer* garage) {
        if (!Popup::init(320.f, 240.f)) return false;
        m_garage = garage;

        this->setTitle("Icon Presets");

        auto saveSpr = ButtonSprite::create("Save Current", "goldFont.fnt", "GJ_button_01.png", 0.75f);
        auto saveBtn = CCMenuItemSpriteExtra::create(saveSpr, this, menu_selector(PresetsPopup::onSavePreset));
        saveBtn->setPosition({m_size.width / 2, 32.f});
        m_buttonMenu->addChild(saveBtn);

        m_listMenu = CCMenu::create();
        m_listMenu->setPosition({m_size.width / 2, m_size.height / 2 + 10.f});
        m_mainLayer->addChild(m_listMenu);

        refreshList();
        return true;
    }

    void refreshList() {
        m_listMenu->removeAllChildren();
        auto presets = Mod::get()->getSavedValue<std::vector<IconPreset>>("presets");

        if (presets.empty()) {
            auto emptyLbl = CCLabelBMFont::create("No saved presets yet!", "bigFont.fnt");
            emptyLbl->setScale(0.45f);
            emptyLbl->setColor({200, 200, 200});
            m_listMenu->addChild(emptyLbl);
            return;
        }

        float startY = (presets.size() - 1) * 18.f;
        for (size_t i = 0; i < presets.size(); ++i) {
            auto& p = presets[i];
            float y = startY - i * 36.f;

            auto loadSpr = ButtonSprite::create(p.name.c_str(), "bigFont.fnt", "GJ_button_04.png", 0.65f);
            auto loadBtn = CCMenuItemSpriteExtra::create(loadSpr, this, menu_selector(PresetsPopup::onLoadPreset));
            loadBtn->setTag(static_cast<int>(i));
            loadBtn->setPosition({-22.f, y});
            m_listMenu->addChild(loadBtn);

            auto delSpr = CCSprite::createWithSpriteFrameName("GJ_deleteIcon_001.png");
            delSpr->setScale(0.75f);
            auto delBtn = CCMenuItemSpriteExtra::create(delSpr, this, menu_selector(PresetsPopup::onDeletePreset));
            delBtn->setTag(static_cast<int>(i));
            delBtn->setPosition({105.f, y});
            m_listMenu->addChild(delBtn);
        }
    }

    void onSavePreset(CCObject*) {
        auto gm = GameManager::sharedState();
        auto presets = Mod::get()->getSavedValue<std::vector<IconPreset>>("presets");

        if (presets.size() >= 6) {
            FLAlertLayer::create("Limit Reached", "Maximum 6 presets supported in v1.0!", "OK")->show();
            return;
        }

        IconPreset p;
        p.name = fmt::format("Preset #{}", presets.size() + 1);
        p.cube = gm->getPlayerFrame();
        p.ship = gm->getPlayerShip();
        p.ball = gm->getPlayerBall();
        p.ufo = gm->getPlayerBird();
        p.wave = gm->getPlayerDart();
        p.robot = gm->getPlayerRobot();
        p.spider = gm->getPlayerSpider();
        p.swing = gm->getPlayerSwing();
        p.jetpack = gm->getPlayerJetpack();
        p.color1 = gm->getPlayerColor();
        p.color2 = gm->getPlayerColor2();
        p.color3 = gm->getPlayerGlowColor();
        p.glow = gm->getPlayerGlow();
        p.streak = gm->getPlayerStreak();
        p.shipFire = gm->getPlayerShipFire();
        p.death = gm->getPlayerDeathEffect();

        presets.push_back(p);
        Mod::get()->setSavedValue("presets", presets);
        refreshList();
    }

    void onLoadPreset(CCObject* sender) {
        int idx = sender->getTag();
        auto presets = Mod::get()->getSavedValue<std::vector<IconPreset>>("presets");
        if (idx < 0 || idx >= static_cast<int>(presets.size())) return;

        auto& p = presets[idx];
        auto gm = GameManager::sharedState();

        gm->setPlayerFrame(p.cube);
        gm->setPlayerShip(p.ship);
        gm->setPlayerBall(p.ball);
        gm->setPlayerBird(p.ufo);
        gm->setPlayerDart(p.wave);
        gm->setPlayerRobot(p.robot);
        gm->setPlayerSpider(p.spider);
        gm->setPlayerSwing(p.swing);
        gm->setPlayerJetpack(p.jetpack);
        gm->setPlayerColor(p.color1);
        gm->setPlayerColor2(p.color2);
        gm->setPlayerColor3(p.color3);
        gm->setPlayerGlow(p.glow);
        gm->setPlayerStreak(p.streak);
        gm->setPlayerShipStreak(p.shipFire);
        gm->setPlayerDeathEffect(p.death);

        if (m_garage) {
            m_garage->updatePlayerColors();
            if (m_garage->m_playerObject) {
                m_garage->m_playerObject->updatePlayerFrame(p.cube, IconType::Cube);
                m_garage->m_playerObject->setGlowOutline(gm->colorForIdx(p.color3));
                m_garage->m_playerObject->enableCustomGlowColor(gm->colorForIdx(p.color3));
                if (!p.glow) {
                    m_garage->m_playerObject->disableGlowOutline();
                }
            }
        }
        Notification::create(fmt::format("Loaded {}!", p.name), NotificationIcon::Success)->show();
    }

    void onDeletePreset(CCObject* sender) {
        int idx = sender->getTag();
        auto presets = Mod::get()->getSavedValue<std::vector<IconPreset>>("presets");
        if (idx < 0 || idx >= static_cast<int>(presets.size())) return;

        presets.erase(presets.begin() + idx);
        Mod::get()->setSavedValue("presets", presets);
        refreshList();
    }

public:
    static PresetsPopup* create(GJGarageLayer* garage) {
        auto ret = new PresetsPopup();
        if (ret->init(garage)) {
            ret->autorelease();
            return ret;
        }
        delete ret;
        return nullptr;
    }
};

class $modify(MyGarageLayer, GJGarageLayer) {
    bool init() {
        if (!GJGarageLayer::init()) return false;

        auto innerSpr = CCSprite::createWithSpriteFrameName("GJ_duplicateBtn_001.png");
        if (!innerSpr) {
            innerSpr = CCSprite::createWithSpriteFrameName("GJ_plusBtn_001.png");
        }
        auto circleSpr = CircleButtonSprite::create(
            innerSpr,
            CircleBaseColor::Green,
            CircleBaseSize::Small
        );
        auto btn = CCMenuItemSpriteExtra::create(circleSpr, this, menu_selector(MyGarageLayer::onOpenPresets));
        btn->setID("icon-presets-btn"_spr);

        if (auto menu = this->getChildByID("shards-menu")) {
            menu->addChild(btn);
            menu->updateLayout();
        } else {
            auto customMenu = CCMenu::create();
            customMenu->setPosition({35.f, 150.f});
            customMenu->addChild(btn);
            this->addChild(customMenu);
        }

        return true;
    }

    void onOpenPresets(CCObject*) {
        PresetsPopup::create(this)->show();
    }
};
