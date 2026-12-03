#include <Geode/Geode.hpp>
#include <Geode/modify/MenuLayer.hpp>

using namespace geode::prelude;

namespace {
    constexpr char const* PROVIDER_KEY = "ai-provider";

    std::string selectedProvider() {
        return Mod::get()->getSavedValue<std::string>(PROVIDER_KEY, "OpenAI");
    }

    void showHub() {
        FLAlertLayer::create(
            "URCLAIM",
            "URCLAIM is running inside Geometry Dash through Geode.\\n\\n"
            "Use MY MODS to view the mods currently installed in Geode.\\n"
            "Choose an AI provider in AI MAKER. Generation and one-tap installation "
            "will be connected after a secure AI/build service is available.",
            "Close"
        )->show();
    }

    void showInstalledMods() {
        auto mods = Loader::get()->getAllMods();
        std::string body = fmt::format("Installed Geode mods: {}\\n\\n", mods.size());

        size_t shown = 0;
        for (auto* mod : mods) {
            if (!mod || mod->isInternal()) continue;
            body += fmt::format("{}\\n{}  |  {}\\n\\n",
                mod->getName(), mod->getID(),
                mod->isOrWillBeEnabled() ? "Enabled" : "Disabled");
            if (++shown >= 14) break;
        }

        if (shown == 0) body += "No user-installed mods were found.";
        else if (mods.size() > shown) body += "Showing the first 14 user mods.";
        FLAlertLayer::create("MY MODS", body, "Close")->show();
    }

    CCMenuItemSpriteExtra* makeButton(char const* text, CCObject* target, SEL_MenuHandler selector) {
        auto label = CCLabelBMFont::create(text, "bigFont.fnt");
        if (!label) return nullptr;
        auto button = CCMenuItemSpriteExtra::create(label, target, selector);
        button->setScale(0.52f);
        return button;
    }
}

class $modify(URCLAIMMenuLayer, MenuLayer) {
    struct Fields {
        CCMenu* providerMenu = nullptr;
    };

    bool init() {
        if (!MenuLayer::init()) return false;

        auto winSize = CCDirector::sharedDirector()->getWinSize();
        auto addRightButton = [&](char const* title, SEL_MenuHandler selector, float y) {
            auto menu = CCMenu::create();
            auto button = makeButton(title, this, selector);
            if (!menu || !button) return;
            menu->addChild(button);
            menu->setPosition({winSize.width - 54.f, y});
            menu->setID("urclaim-menu-button");
            this->addChild(menu, 100);
        };

        addRightButton("URCLAIM", menu_selector(URCLAIMMenuLayer::onURCLAIM), winSize.height * 0.68f);
        addRightButton("MY MODS", menu_selector(URCLAIMMenuLayer::onMyMods), winSize.height * 0.56f);
        addRightButton("AI MAKER", menu_selector(URCLAIMMenuLayer::onAIMaker), winSize.height * 0.44f);

        m_fields->providerMenu = CCMenu::create();
        if (m_fields->providerMenu) {
            const char* labels[] = {"OPENAI", "GEMINI", "FLEX AI"};
            SEL_MenuHandler selectors[] = {
                menu_selector(URCLAIMMenuLayer::onOpenAI),
                menu_selector(URCLAIMMenuLayer::onGemini),
                menu_selector(URCLAIMMenuLayer::onFlexible)
            };
            for (int i = 0; i < 3; ++i) {
                auto button = makeButton(labels[i], this, selectors[i]);
                if (button) {
                    button->setPosition({0.f, -static_cast<float>(i) * 32.f});
                    m_fields->providerMenu->addChild(button);
                }
            }
            m_fields->providerMenu->setPosition({winSize.width - 62.f, winSize.height * 0.34f});
            m_fields->providerMenu->setID("urclaim-ai-provider-menu");
            m_fields->providerMenu->setVisible(false);
            this->addChild(m_fields->providerMenu, 101);
        }
        return true;
    }

    void onURCLAIM(CCObject*) { showHub(); }
    void onMyMods(CCObject*) { showInstalledMods(); }

    void onAIMaker(CCObject*) {
        if (!m_fields->providerMenu) {
            FLAlertLayer::create("AI MAKER", "Provider menu could not be created.", "Close")->show();
            return;
        }
        m_fields->providerMenu->setVisible(!m_fields->providerMenu->isVisible());
        FLAlertLayer::create(
            "AI MAKER",
            fmt::format("Selected provider: {}\\n\\nChoose OPENAI, GEMINI, or FLEX AI from the menu. "
                        "This saves your preference. AI code generation and mod building are not connected yet.",
                        selectedProvider()),
            "Close"
        )->show();
    }

    void saveProvider(char const* provider) {
        Mod::get()->setSavedValue<std::string>(PROVIDER_KEY, provider);
        FLAlertLayer::create(
            "AI PROVIDER SAVED",
            fmt::format("{} is now your selected AI provider. Actual AI generation still needs a secure backend.",
                        provider),
            "OK"
        )->show();
        if (m_fields->providerMenu) m_fields->providerMenu->setVisible(false);
    }

    void onOpenAI(CCObject*) { saveProvider("OpenAI"); }
    void onGemini(CCObject*) { saveProvider("Google Gemini"); }
    void onFlexible(CCObject*) { saveProvider("Flexible AI"); }
};
