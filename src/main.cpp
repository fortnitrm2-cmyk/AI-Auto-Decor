#include <Geode/Geode.hpp>
#include <Geode/modify/EditorUI.hpp>

using namespace geode::prelude;

class $modify(AIEditorUI, EditorUI) {
    CCNode* m_adButton = nullptr;

    CCPoint m_lastTouch = CCPointZero;
    bool m_touchingButton = false;
    bool m_draggedButton = false;

    bool init(LevelEditorLayer* layer) {
        if (!EditorUI::init(layer)) {
            return false;
        }

        // Компактная квадратная кнопка
        auto button = CCMenuItemSpriteExtra::create(
            ButtonSprite::create(
                "AD",
                30,
                true,
                "bigFont.fnt",
                "GJ_button_06.png",
                40,
                0.65f
            ),
            this,
            menu_selector(AIEditorUI::onAD)
        );

        button->setColor({180, 90, 255});
        button->setScale(0.85f);

        auto menu = CCMenu::create();
        menu->setID("ai-auto-decor-menu"_spr);
        menu->setPosition({0, 0});

        auto winSize =
            CCDirector::sharedDirector()->getWinSize();

        button->setPosition({
            48.f,
            winSize.height / 2.f
        });

        menu->addChild(button);
        this->addChild(menu, 1000);

        m_adButton = button;

        return true;
    }

    void onAD(CCObject*) {
        FLAlertLayer::create(
            "AI Auto Decor",
            "AI Auto Decor is ready!",
            "OK"
        )->show();
    }

    void onEnter() {
        EditorUI::onEnter();

        CCDirector::sharedDirector()
            ->getTouchDispatcher()
            ->addTargetedDelegate(this, -128, true);
    }

    void onExit() {
        CCDirector::sharedDirector()
            ->getTouchDispatcher()
            ->removeDelegate(this);

        EditorUI::onExit();
    }

    bool ccTouchBegan(CCTouch* touch, CCEvent*) {
        if (!m_adButton) return false;

        CCPoint point =
            this->convertToNodeSpace(touch->getLocation());

        if (!m_adButton->boundingBox().containsPoint(point)) {
            return false;
        }

        m_touchingButton = true;
        m_draggedButton = false;
        m_lastTouch = point;

        return true;
    }

    void ccTouchMoved(CCTouch* touch, CCEvent*) {
        if (!m_touchingButton || !m_adButton) return;

        CCPoint point =
            this->convertToNodeSpace(touch->getLocation());

        CCPoint delta = point - m_lastTouch;

        if (fabsf(delta.x) > 3.f || fabsf(delta.y) > 3.f) {
            m_draggedButton = true;
        }

        if (m_draggedButton) {
            CCPoint pos = m_adButton->getPosition() + delta;

            auto winSize =
                CCDirector::sharedDirector()->getWinSize();

            auto half = m_adButton->getContentSize() *
                        m_adButton->getScale() * 0.5f;

            pos.x = std::max(
                half.width,
                std::min(winSize.width - half.width, pos.x)
            );

            pos.y = std::max(
                half.height,
                std::min(winSize.height - half.height, pos.y)
            );

            m_adButton->setPosition(pos);
        }

        m_lastTouch = point;
    }

    void ccTouchEnded(CCTouch*, CCEvent*) {
        if (!m_touchingButton) return;

        if (!m_draggedButton) {
            onAD(nullptr);
        }

        m_touchingButton = false;
        m_draggedButton = false;
    }

    void ccTouchCancelled(CCTouch*, CCEvent*) {
        m_touchingButton = false;
        m_draggedButton = false;
    }
};