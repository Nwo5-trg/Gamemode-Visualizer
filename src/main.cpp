#include <Geode/modify/EditLevelLayer.hpp>
#include <Geode/modify/LevelInfoLayer.hpp>
#include <Geode/modify/PauseLayer.hpp>
#include "GamemodeVisualizerPopup.hpp"
#include "Variables.hpp"

using namespace geode::prelude;

class $modify(UwUPauseLayer, PauseLayer) {
    void customSetup() {
        PauseLayer::customSetup();
        Variables::updateSettings();
        if (!PlayLayer::get() || !PlayLayer::get()->m_level || PlayLayer::get()->m_level->isPlatformer() || !Variables::enabled) return;
        if (auto menu = this->getChildByID("left-button-menu")) {
            auto button = CCMenuItemSpriteExtra::create(
                CircleButtonSprite::create(CCSprite::create("button.png"_spr), 
                CircleBaseColor::Green, CircleBaseSize::Tiny), 
                this, menu_selector(UwUPauseLayer::onVisualizeGamemodes)
            );
            menu->addChild(button);
            menu->updateLayout();
        }
    }

    void onVisualizeGamemodes(CCObject* sender) {
        Variables::updateSettings();
        if (!PlayLayer::get() || !PlayLayer::get()->m_level || !Variables::enabled) return;
        if (!PlayLayer::get()->m_level->m_levelString.empty()) {
            GamemodeVisualizerPopup::create(PlayLayer::get()->m_level)->show();
        } else if (PlayLayer::get()->m_level->m_levelType == GJLevelType::Main) {
            GamemodeVisualizerPopup::create(LevelTools::getLevel(PlayLayer::get()->m_level->m_levelID.value(), false))->show();
        } else {
            Notification::create("Level string is empty. No visualization available!")->show();
        }
    }
};

class $modify(UwUInfoLayer, LevelInfoLayer) {
    bool init(GJGameLevel* level, bool challenge) {
        if (!LevelInfoLayer::init(level, challenge)) return false;
        Variables::updateSettings();
        if (m_level->isPlatformer() || !Variables::enabled) return true;
        if (auto menu = this->getChildByID("left-side-menu")) {
            auto button = CCMenuItemSpriteExtra::create(
                CircleButtonSprite::create(CCSprite::create("button.png"_spr), 
                CircleBaseColor::Green, CircleBaseSize::Medium), 
                this, menu_selector(UwUInfoLayer::onVisualizeGamemodes)
            );
            menu->addChild(button);
            menu->updateLayout();
        }
        return true;
    }

    void onVisualizeGamemodes(CCObject* sender) {
        Variables::updateSettings();
        if (!Variables::enabled || !m_level) return;
        if (!m_level->m_levelString.empty()) {
            GamemodeVisualizerPopup::create(m_level)->show();
        } else if (PlayLayer::get()->m_level->m_levelType == GJLevelType::Main) {
            GamemodeVisualizerPopup::create(LevelTools::getLevel(m_level->m_levelID.value(), false))->show();
        } else {
            Notification::create("Level string is empty. No visualization available!")->show();
        }
    }
};

class $modify(EditUwULayer, EditLevelLayer) {
    bool init(GJGameLevel* p0) {
        if (!EditLevelLayer::init(p0)) return false;
        Variables::updateSettings();
        if (m_level->isPlatformer() || !Variables::enabled) return true;
        if (auto menu = this->getChildByID("folder-menu")) {
            auto button = CCMenuItemSpriteExtra::create(
                CircleButtonSprite::create(CCSprite::create("button.png"_spr),
                CircleBaseColor::Green, CircleBaseSize::Medium),
                this, menu_selector(EditUwULayer::onVisualizeGamemodes)
            );
            menu->addChild(button);
            menu->updateLayout();
        }
        return true;
    }

    void onVisualizeGamemodes(CCObject* sender) {
        Variables::updateSettings();
        if (!Variables::enabled || !m_level) return;
        if (!m_level->m_levelString.empty()) {
            GamemodeVisualizerPopup::create(m_level)->show();
        } else if (PlayLayer::get()->m_level->m_levelType == GJLevelType::Main) {
            GamemodeVisualizerPopup::create(LevelTools::getLevel(m_level->m_levelID.value(), false))->show();
        } else {
            Notification::create("Level string is empty. No visualization available!")->show();
        }
    }
};