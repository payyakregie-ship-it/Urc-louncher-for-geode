#include <Geode/Geode.hpp>
#include <Geode/modify/MenuLayer.hpp>

using namespace geode::prelude;

namespace {
    void showHub() {
        FLAlertLayer::create(
            "URCLAIM",
            "URCLAIM is running inside Geometry Dash through Geode.\n\n"
            "Use MY MODS to view the mods currently installed in Geode.\n"
            "AI MAKER is shown as unavailable until a secure generation service is connected.\n\n"
            "Only install .geode files made for your Geometry Dash and Geode versions.",
            "Close"
        )->show();
    }

    void showInstalledMods() {
        auto mods = Loader::get()->getAllMods();
        std::string body = fmt::format("Installed Geode mods: {}\n\n", mods.size());

        size_t shown = 0;
        for (auto* mod : mods) {
            if (!mod || mod->isInternal()) {
                continue;
            }

            body += fmt::format(
                "{}\n{}  |  {}\n\n",
                mod->getName(),
                mod->getID(),
                mod->isOrWillBeEnabled() ? "Enabled" : "Disabled"
            );

            if (++shown >= 14) {
                break;
            }
        }

        if (shown == 0) {
            body += "No user-installed mods were found.";
        } else if (mods.size() > shown) {
            body += "Showing the first 14 user mods.";
        }

        FLAlertLayer::create("MY MODS", body, "Close")->show();
    }

    void showAIMaker() {
        FLAlertLayer::create(
            "URCLAIM AI MAKER",
            "AI mod generation is not connected yet. A real AI Maker needs a secure online service; "
            "a private API key must not be placed inside a public .geode file.\n\n"
            "This button will be connected after the service is set up.",
            "Close"
        )->show();
    }

    CCMenuItemSpriteExtra* makeButton(
        char const* text,
        CCObject* target,
        SEL_MenuHandler selector
    ) {
        auto label = CCLabelBMFont::create(text, "bigFont.fnt");
        if (!label) {
            return nullptr;
        }

        auto button = CCMenuItemSpriteExtra::create(label, target, selector);
        button->setScale(0.62f);
        return button;
    }
}

class $modify(URCLAIMMenuLayer, MenuLayer) {
    bool init() {
        if (!MenuLayer::init()) {
            return false;
        }

        auto winSize = CCDirector::sharedDirector()->getWinSize();

        auto addRightButton = [&](char const* title, SEL_MenuHandler selector, float y) {
            auto menu = CCMenu::create();
            auto button = makeButton(title, this, selector);

            if (!menu || !button) {
                log::error("URCLAIM: failed to create {} button", title);
                return;
            }

            menu->addChild(button);
            menu->setPosition({winSize.width - 54.f, y});
            menu->setID("urclaim-menu-button");
            this->addChild(menu, 100);
        };

        addRightButton("URCLAIM", menu_selector(URCLAIMMenuLayer::onURCLAIM), winSize.height * 0.68f);
        addRightButton("MY MODS", menu_selector(URCLAIMMenuLayer::onMyMods), winSize.height * 0.56f);
        addRightButton("AI MAKER", menu_selector(URCLAIMMenuLayer::onAIMaker), winSize.height * 0.44f);

        return true;
    }

    void onURCLAIM(CCObject*) {
        showHub();
    }

    void onMyMods(CCObject*) {
        showInstalledMods();
    }

    void onAIMaker(CCObject*) {
        showAIMaker();
    }
};
