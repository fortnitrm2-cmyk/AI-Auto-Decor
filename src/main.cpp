#include <Geode/Geode.hpp>
#include <Geode/modify/EditorUI.hpp>
#include <Geode/ui/Layout.hpp>

#include <string>

using namespace geode::prelude;

static size_t getSelectionCount(EditorUI* editor) {
    auto selected = editor->getSelectedObjects();
    if (!selected) return 0;

    size_t count = 0;
    for (auto object : CCArrayExt<GameObject*>(selected)) {
        if (object) ++count;
    }
    return count;
}

class AIDecorPopup : public Popup {
protected:
    CCLabelBMFont* m_styleStatus = nullptr;
    std::string m_selectedStyle = "HELL";

    bool init(size_t selectedCount) {
        auto win = CCDirector::sharedDirector()->getWinSize();

        float width = win.width * 0.92f;
        float height = win.height * 0.86f;

        if (!Popup::init(width, height))
            return false;

        this->setTitle("AI AUTO DECOR");

        // Используем реальные размеры окна Popup
        const float w = m_size.width;
        const float h = m_size.height;

        // Центры трёх панелей
        const float leftX = -w * 0.345f;
        const float centerX = 0.f;
        const float rightX = w * 0.345f;

        const float panelY = -h * 0.025f;
        const float panelH = h * 0.72f;

        // Все элементы добавляются во внутренний слой Popup
        auto addPanel = [&](float x, float panelWidth, ccColor4B color) {
            auto panel = CCLayerColor::create(
                color,
                panelWidth,
                panelH
            );

            m_mainLayer->addChildAtPosition(
                panel,
                Anchor::Center,
                ccp(x, panelY)
            );
        };

        // Фиолетовые панели
        addPanel(leftX, w * 0.29f, ccc4(42, 18, 75, 250));
        addPanel(centerX, w * 0.37f, ccc4(29, 13, 54, 250));
        addPanel(rightX, w * 0.29f, ccc4(42, 18, 75, 250));

        // Заголовок левой панели
        auto styleTitle = CCLabelBMFont::create(
            "STYLES",
            "bigFont.fnt"
        );
        styleTitle->setScale(0.55f);

        m_mainLayer->addChildAtPosition(
            styleTitle,
            Anchor::Center,
            ccp(leftX, h * 0.255f)
        );

        // Кнопки стилей
        const char* styles[] = {
            "HELL", "GLOW", "SPACE", "TECH",
            "NATURE", "FUTURE", "RETRO", "VOID"
        };

        auto styleMenu = CCMenu::create();
        styleMenu->setPosition({0, 0});

        float gapX = w * 0.066f;
        float gapY = h * 0.095f;
        float startY = h * 0.105f;

        for (int i = 0; i < 8; i++) {
            auto sprite = ButtonSprite::create(
                styles[i],
                "bigFont.fnt",
                "GJ_button_06.png",
                0.65f
            );

            auto button = CCMenuItemSpriteExtra::create(
                sprite,
                this,
                menu_selector(AIDecorPopup::onStyle)
            );

            button->setTag(i);
            button->setScale(0.68f);

            int col = i % 4;
            int row = i / 4;

            button->setPosition({
                (col - 1.5f) * gapX,
                startY - row * gapY
            });

            styleMenu->addChild(button);
        }

        m_mainLayer->addChildAtPosition(
            styleMenu,
            Anchor::Center,
            ccp(leftX, 0)
        );

        // Текущий стиль
        m_styleStatus = CCLabelBMFont::create(
            "STYLE: HELL",
            "bigFont.fnt"
        );
        m_styleStatus->setScale(0.42f);

        m_mainLayer->addChildAtPosition(
            m_styleStatus,
            Anchor::Center,
            ccp(leftX, -h * 0.235f)
        );

        // Центральная панель
        auto previewTitle = CCLabelBMFont::create(
            "PREVIEW",
            "bigFont.fnt"
        );
        previewTitle->setScale(0.55f);

        m_mainLayer->addChildAtPosition(
            previewTitle,
            Anchor::Center,
            ccp(centerX, h * 0.255f)
        );

        auto preview = CCLayerColor::create(
            ccc4(10, 7, 23, 255),
            w * 0.33f,
            h * 0.43f
        );

        m_mainLayer->addChildAtPosition(
            preview,
            Anchor::Center,
            ccp(centerX, -h * 0.025f)
        );

        auto previewText = CCLabelBMFont::create(
            "LEVEL PREVIEW",
            "bigFont.fnt"
        );
        previewText->setScale(0.45f);

        m_mainLayer->addChildAtPosition(
            previewText,
            Anchor::Center,
            ccp(centerX, -h * 0.025f)
        );

        std::string countText =
            "Selected objects: " + std::to_string(selectedCount);

        auto selectionLabel = CCLabelBMFont::create(
            countText.c_str(),
            "bigFont.fnt"
        );
        selectionLabel->setScale(0.40f);

        m_mainLayer->addChildAtPosition(
            selectionLabel,
            Anchor::Center,
            ccp(centerX, -h * 0.285f)
        );

        // Правая панель — AI CHAT
        auto chatTitle = CCLabelBMFont::create(
            "AI CHAT",
            "bigFont.fnt"
        );
        chatTitle->setScale(0.55f);

        m_mainLayer->addChildAtPosition(
            chatTitle,
            Anchor::Center,
            ccp(rightX, h * 0.255f)
        );

        auto chatMessage = CCLabelBMFont::create(
            "Hello!\n"
            "Describe your idea.\n"
            "AI connection is\n"
            "not ready yet.",
            "bigFont.fnt"
        );
        chatMessage->setScale(0.39f);

        m_mainLayer->addChildAtPosition(
            chatMessage,
            Anchor::Center,
            ccp(rightX, h * 0.045f)
        );

        auto chatHint = CCLabelBMFont::create(
            "AI: NOT CONNECTED",
            "bigFont.fnt"
        );
        chatHint->setScale(0.32f);

        m_mainLayer->addChildAtPosition(
            chatHint,
            Anchor::Center,
            ccp(rightX, -h * 0.235f)
        );

        return true;
    }

    void onStyle(CCObject* sender) {
        const char* styles[] = {
            "HELL", "GLOW", "SPACE", "TECH",
            "NATURE", "FUTURE", "RETRO", "VOID"
        };

        int index = sender->getTag();
        if (index < 0 || index >= 8)
            return;

        m_selectedStyle = styles[index];

        std::string text = "STYLE: " + m_selectedStyle;
        m_styleStatus->setString(text.c_str());
    }

public:
    static AIDecorPopup* create(size_t selectedCount) {
        auto ret = new AIDecorPopup();

        if (ret->init(selectedCount)) {
            ret->autorelease();
            return ret;
        }

        delete ret;
        return nullptr;
    }
};

class $modify(AIEditorUI, EditorUI) {
    bool init(LevelEditorLayer* layer) {
        if (!EditorUI::init(layer))
            return false;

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

        auto menu = CCMenu::create();
        menu->setPosition({0, 0});

        auto win = CCDirector::sharedDirector()->getWinSize();

        button->setPosition({
            48.f,
            win.height / 2.f
        });

        menu->addChild(button);
        this->addChild(menu, 1000);

        return true;
    }

    void onAI(CCObject*) {
        auto popup = AIDecorPopup::create(
            getSelectionCount(this)
        );

        if (popup) {
            popup->show();
        }
    }
};