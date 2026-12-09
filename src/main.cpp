#include <Geode/Geode.hpp>
#include <Geode/modify/EditorUI.hpp>

#include <string>
#include <vector>

using namespace geode::prelude;

// Получение количества выделенных объектов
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
    CCLabelBMFont* m_selectionLabel = nullptr;

    std::string m_selectedStyle = "HELL";

    bool init(size_t selectedCount) {
        auto win = CCDirector::sharedDirector()->getWinSize();

        float width = win.width * 0.92f;
        float height = win.height * 0.86f;

        if (!Popup::init(width, height))
            return false;

        this->setTitle("AI AUTO DECOR");

        float leftX = -width * 0.34f;
        float centerX = 0.f;
        float rightX = width * 0.34f;

        float panelY = -height * 0.025f;
        float panelH = height * 0.72f;

        // Создание цветной панели
        auto addPanel = [&](float x, float w) {
            auto panel = CCLayerColor::create(
                ccc4(35, 18, 62, 245),
                w,
                panelH
            );

            panel->setAnchorPoint({0.5f, 0.5f});
            panel->setPosition({x, panelY});
            this->addChild(panel, -1);
        };

        addPanel(leftX, width * 0.29f);
        addPanel(centerX, width * 0.37f);
        addPanel(rightX, width * 0.26f);

        // Заголовок левой панели
        auto styleTitle = CCLabelBMFont::create(
            "STYLES",
            "bigFont.fnt"
        );
        styleTitle->setScale(0.55f);
        styleTitle->setPosition({
            leftX,
            height * 0.28f
        });
        this->addChild(styleTitle);

        // Восемь стилей
        const char* styles[] = {
            "HELL", "GLOW", "SPACE", "TECH",
            "NATURE", "FUTURE", "RETRO", "VOID"
        };

        auto styleMenu = CCMenu::create();
        styleMenu->setPosition({0, 0});

        float startY = height * 0.13f;
        float gapX = width * 0.078f;
        float gapY = height * 0.105f;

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
            button->setScale(0.72f);

            int col = i % 4;
            int row = i / 4;

            button->setPosition({
                leftX + (col - 1.5f) * gapX,
                startY - row * gapY
            });

            styleMenu->addChild(button);
        }

        this->addChild(styleMenu);

        // Статус выбранного стиля
        m_styleStatus = CCLabelBMFont::create(
            "STYLE: HELL",
            "bigFont.fnt"
        );
        m_styleStatus->setScale(0.45f);
        m_styleStatus->setPosition({
            leftX,
            -height * 0.18f
        });
        this->addChild(m_styleStatus);

        // Центральный предпросмотр
        auto previewTitle = CCLabelBMFont::create(
            "PREVIEW",
            "bigFont.fnt"
        );
        previewTitle->setScale(0.55f);
        previewTitle->setPosition({
            centerX,
            height * 0.28f
        });
        this->addChild(previewTitle);

        auto preview = CCLayerColor::create(
            ccc4(12, 8, 24, 255),
            width * 0.34f,
            height * 0.43f
        );
        preview->setPosition({
            -width * 0.17f,
            -height * 0.16f
        });
        this->addChild(preview);

        auto previewText = CCLabelBMFont::create(
            "LEVEL PREVIEW",
            "bigFont.fnt"
        );
        previewText->setScale(0.45f);
        previewText->setPosition({
            centerX,
            -height * 0.025f
        });
        this->addChild(previewText);

        m_selectionLabel = CCLabelBMFont::create(
            "Selected objects: 0",
            "bigFont.fnt"
        );
        m_selectionLabel->setScale(0.42f);
        m_selectionLabel->setPosition({
            centerX,
            -height * 0.34f
        });
        this->addChild(m_selectionLabel);

        auto countText =
            "Selected objects: " +
            std::to_string(selectedCount);

        m_selectionLabel->setString(countText.c_str());

        // Правая панель — ИИ-чат
        auto chatTitle = CCLabelBMFont::create(
            "AI CHAT",
            "bigFont.fnt"
        );
        chatTitle->setScale(0.55f);
        chatTitle->setPosition({
            rightX,
            height * 0.28f
        });
        this->addChild(chatTitle);

        auto chatMessage = CCLabelBMFont::create(
            "Hello! Describe your\n"
            "decoration idea.\n"
            "I will help create it!",
            "bigFont.fnt"
        );
        chatMessage->setScale(0.42f);
        chatMessage->setPosition({
            rightX,
            height * 0.10f
        });
        this->addChild(chatMessage);

        auto chatHint = CCLabelBMFont::create(
            "AI connection: not ready",
            "bigFont.fnt"
        );
        chatHint->setScale(0.34f);
        chatHint->setPosition({
            rightX,
            -height * 0.25f
        });
        this->addChild(chatHint);

        return true;
    }

    void onStyle(CCObject* sender) {
        const char* styles[] = {
            "HELL", "GLOW", "SPACE", "TECH",
            "NATURE", "FUTURE", "RETRO", "VOID"
        };

        int index = sender->getTag();
        if (index < 0 || index >= 8) return;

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
        auto count = getSelectionCount(this);

        auto popup = AIDecorPopup::create(count);
        if (popup) {
            popup->show();
        }
    }
};