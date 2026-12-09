#include <Geode/Geode.hpp>
#include <Geode/modify/EditorUI.hpp>

using namespace geode::prelude;

class $modify(AIEditorUI, EditorUI) {
    bool init(LevelEditorLayer* layer) {
        if (!EditorUI::init(layer)) {
            return false;
        }

        auto menu = CCMenu::create();
        menu->setID("ai-auto-decor-menu"_spr);
        menu->setPosition({0, 0});

        auto sprite = ButtonSprite::create(
            "AD",
            "bigFont.fnt",
            "GJ_button_06.png",
            0.8f
        );

        auto button = CCMenuItemSpriteExtra::create(
            sprite,
            this,
            menu_selector(AIEditorUI::onAD)
        );

        auto winSize = CCDirector::sharedDirector()->getWinSize();
        button->setPosition({45.f, winSize.height / 2});

        menu->addChild(button);
        this->addChild(menu, 100);

        return true;
    }

    void onAD(CCObject*) {
        FLAlertLayer::create(
            "AI Auto Decor",
            "AD button is working!",
            "OK"
        )->show();
    }
};