#include <Geode/Geode.hpp>
#include <Geode/modify/EditorUI.hpp>

#include <vector>
#include <string>
#include <cmath>

using namespace geode::prelude;

// Данные объекта, которые понадобятся ИИ
struct AIObjectData {
    int id;
    float x;
    float y;
    float rotation;
    float scaleX;
    float scaleY;
};

// Собираем выделенные объекты
static std::vector<AIObjectData> getSelectedObjects(EditorUI* editor) {
    std::vector<AIObjectData> result;

    auto selected = editor->getSelectedObjects();

    if (!selected) {
        return result;
    }

    for (auto object : CCArrayExt<GameObject*>(selected)) {
        if (!object) continue;

        auto pos = object->getPosition();

        AIObjectData data;
        data.id = object->m_objectID;
        data.x = pos.x;
        data.y = pos.y;
        data.rotation = object->getRotation();
        data.scaleX = object->m_scaleX;
        data.scaleY = object->m_scaleY;

        result.push_back(data);
    }

    return result;
}

class $modify(AIEditorUI, EditorUI) {

    bool init(LevelEditorLayer* layer) {
        if (!EditorUI::init(layer)) {
            return false;
        }

        auto sprite = ButtonSprite::create(
            "AI",
            "bigFont.fnt",
            "GJ_button_06.png",
            0.8f
        );

        auto button = CCMenuItemSpriteExtra::create(
            sprite,
            this,
            menu_selector(AIEditorUI::onAI)
        );

        button->setScale(0.8f);

        auto menu = CCMenu::create();
        menu->setID("ai-auto-decor-menu"_spr);
        menu->setPosition({0, 0});

        auto size = CCDirector::sharedDirector()->getWinSize();

        button->setPosition({
            48.f,
            size.height / 2.f
        });

        menu->addChild(button);
        this->addChild(menu, 1000);

        return true;
    }

    void onAI(CCObject*) {
        auto objects = getSelectedObjects(this);

        if (objects.empty()) {
            FLAlertLayer::create(
                "AI Auto Decor",
                "Сначала выдели объекты в редакторе!",
                "OK"
            )->show();

            return;
        }

        std::string message =
            "Выделено объектов: " +
            std::to_string(objects.size());

        message += "\n\nДанные объектов получены.";

        FLAlertLayer::create(
            "AI Auto Decor",
            message.c_str(),
            "OK"
        )->show();
    }
};