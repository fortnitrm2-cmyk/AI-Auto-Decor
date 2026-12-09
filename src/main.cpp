#include <Geode/Geode.hpp>
#include <Geode/modify/EditorUI.hpp>
#include <Geode/ui/Layout.hpp>

#include <string>
#include <functional>
#include <algorithm>

using namespace geode::prelude;

// Подсчёт выделенных объектов
static size_t getSelectionCount(EditorUI* editor) {
    auto selected = editor->getSelectedObjects();
    if (!selected) return 0;

    size_t count = 0;
    for (auto object : CCArrayExt<GameObject*>(selected)) {
        if (object) ++count;
    }
    return count;
}

// Главное окно AI Auto Decor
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

        const float w = m_size.width;
        const float h = m_size.height;

        const float leftX = -w * 0.345f;
        const float centerX = 0.f;
        const float rightX = w * 0.345f;

        const float panelY = -h * 0.025f;
        const float panelH = h * 0.72f;

        auto addPanel = [&](float x, float panelWidth, ccColor4B color) {
            auto panel = CCLayerColor::create(
                color, panelWidth, panelH
            );

            panel->ignoreAnchorPointForPosition(false);

            m_mainLayer->addChildAtPosition(
                panel, Anchor::Center, ccp(x, panelY)
            );
        };

        // Три панели
        addPanel(leftX, w * 0.29f, ccc4(42, 18, 75, 250));
        addPanel(centerX, w * 0.37f, ccc4(29, 13, 54, 250));
        addPanel(rightX, w * 0.29f, ccc4(42, 18, 75, 250));

        // Стили
        auto styleTitle = CCLabelBMFont::create(
            "STYLES", "bigFont.fnt"
        );
        styleTitle->setScale(0.55f);

        m_mainLayer->addChildAtPosition(
            styleTitle, Anchor::Center, ccp(leftX, h * 0.255f)
        );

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
                styles[i], "bigFont.fnt",
                "GJ_button_06.png", 0.65f
            );

            auto button = CCMenuItemSpriteExtra::create(
                sprite, this,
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
            styleMenu, Anchor::Center, ccp(leftX, 0)
        );

        m_styleStatus = CCLabelBMFont::create(
            "STYLE: HELL", "bigFont.fnt"
        );
        m_styleStatus->setScale(0.42f);

        m_mainLayer->addChildAtPosition(
            m_styleStatus, Anchor::Center,
            ccp(leftX, -h * 0.235f)
        );

        // Предпросмотр
        auto previewTitle = CCLabelBMFont::create(
            "PREVIEW", "bigFont.fnt"
        );
        previewTitle->setScale(0.55f);

        m_mainLayer->addChildAtPosition(
            previewTitle, Anchor::Center,
            ccp(centerX, h * 0.255f)
        );

        auto preview = CCLayerColor::create(
            ccc4(10, 7, 23, 255),
            w * 0.33f, h * 0.43f
        );
        preview->ignoreAnchorPointForPosition(false);

        m_mainLayer->addChildAtPosition(
            preview, Anchor::Center,
            ccp(centerX, -h * 0.025f)
        );

        auto previewText = CCLabelBMFont::create(
            "LEVEL PREVIEW", "bigFont.fnt"
        );
        previewText->setScale(0.45f);

        m_mainLayer->addChildAtPosition(
            previewText, Anchor::Center,
            ccp(centerX, -h * 0.025f)
        );

        std::string countText =
            "Selected objects: " + std::to_string(selectedCount);

        auto selectionLabel = CCLabelBMFont::create(
            countText.c_str(), "bigFont.fnt"
        );
        selectionLabel->setScale(0.40f);

        m_mainLayer->addChildAtPosition(
            selectionLabel, Anchor::Center,
            ccp(centerX, -h * 0.285f)
        );

        // AI Chat — пока без подключения к настоящей модели
        auto chatTitle = CCLabelBMFont::create(
            "AI CHAT", "bigFont.fnt"
        );
        chatTitle->setScale(0.55f);

        m_mainLayer->addChildAtPosition(
            chatTitle, Anchor::Center,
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
            chatMessage, Anchor::Center,
            ccp(rightX, h * 0.045f)
        );

        auto chatHint = CCLabelBMFont::create(
            "AI: NOT CONNECTED", "bigFont.fnt"
        );
        chatHint->setScale(0.32f);

        m_mainLayer->addChildAtPosition(
            chatHint, Anchor::Center,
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

// Перетаскиваемая кнопка AI
class DraggableAIButton : public CCNode {
protected:
    EditorUI* m_editor = nullptr;
    std::function<void()> m_onClick;

    bool m_isDragging = false;
    Vec2 m_touchOffset = Vec2::ZERO;

    bool init(EditorUI* editor, std::function<void()> callback) {
        if (!CCNode::init())
            return false;

        m_editor = editor;
        m_onClick = callback;

        const float buttonSize = 48.f;

        this->setContentSize({buttonSize, buttonSize});
        this->setAnchorPoint({0.5f, 0.5f});

        // Неоновая подложка
        auto glow = CCScale9Sprite::create("square02b_001.png");
        if (!glow) return false;

        glow->setContentSize({buttonSize + 10.f, buttonSize + 10.f});
        glow->setPosition({buttonSize / 2.f, buttonSize / 2.f});
        glow->setColor({150, 65, 255});
        glow->setOpacity(100);

        this->addChild(glow);

        // Фиолетовый скруглённый квадрат
        auto background = CCScale9Sprite::create("square02b_001.png");
        if (!background) return false;

        background->setContentSize({buttonSize, buttonSize});
        background->setPosition({buttonSize / 2.f, buttonSize / 2.f});
        background->setColor({105, 35, 205});

        this->addChild(background);

        // Надпись AI
        auto label = CCLabelBMFont::create("AI", "bigFont.fnt");
        label->setScale(0.65f);
        label->setPosition({buttonSize / 2.f, buttonSize / 2.f});

        this->addChild(label);

        // Обработка касаний
        auto listener = EventListenerTouchOneByOne::create();
        listener->setSwallowTouches(true);

        listener->onTouchBegan = [this](Touch* touch, Event*) {
            if (!this->getParent())
                return false;

            auto parent = this->getParent();
            auto point = parent->convertToNodeSpace(
                touch->getLocation()
            );

            if (!this->getBoundingBox().containsPoint(point))
                return false;

            m_isDragging = false;
            m_touchOffset = this->getPosition() - point;

            return true;
        };

        listener->onTouchMoved = [this](Touch* touch, Event*) {
            if (!this->getParent())
                return;

            auto parent = this->getParent();
            auto point = parent->convertToNodeSpace(
                touch->getLocation()
            );

            Vec2 newPosition = point + m_touchOffset;

            Vec2 startPosition = this->getPosition();
            if ((newPosition - startPosition).length() > 8.f) {
                m_isDragging = true;
            }

            if (!m_isDragging)
                return;

            auto size = parent->getContentSize();

            if (size.width <= 0 || size.height <= 0) {
                size = CCDirector::sharedDirector()->getWinSize();
            }

            const float half = this->getContentSize().width / 2.f;

            newPosition.x = std::clamp(
                newPosition.x, half, size.width - half
            );
            newPosition.y = std::clamp(
                newPosition.y, half, size.height - half
            );

            this->setPosition(newPosition);
        };

        listener->onTouchEnded = [this](Touch*, Event*) {
            if (!m_isDragging && m_onClick) {
                m_onClick();
            }

            m_isDragging = false;
        };

        listener->onTouchCancelled = [this](Touch*, Event*) {
            m_isDragging = false;
        };

        _eventDispatcher->addEventListenerWithSceneGraphPriority(
            listener, this
        );

        return true;
    }

public:
    static DraggableAIButton* create(
        EditorUI* editor,
        std::function<void()> callback
    ) {
        auto ret = new DraggableAIButton();

        if (ret->init(editor, callback)) {
            ret->autorelease();
            return ret;
        }

        delete ret;
        return nullptr;
    }
};

// Подключение кнопки к редактору
class $modify(AIEditorUI, EditorUI) {
    bool init(LevelEditorLayer* layer) {
        if (!EditorUI::init(layer))
            return false;

        auto win = CCDirector::sharedDirector()->getWinSize();

        auto button = DraggableAIButton::create(
            this,
            [this]() {
                auto popup = AIDecorPopup::create(
                    getSelectionCount(this)
                );

                if (popup) {
                    popup->show();
                }
            }
        );

        if (!button)
            return true;

        button->setPosition({
            48.f,
            win.height / 2.f
        });

        this->addChild(button, 1000);

        return true;
    }
};