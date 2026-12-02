#include <Geode/Geode.hpp>
#include <Geode/modify/MenuLayer.hpp>

using namespace geode::prelude;

class $modify(URCLAIMMenuLayer, MenuLayer) {
    bool init() {
        if (!MenuLayer::init()) {
            return false;
        }

        auto winSize = CCDirector::sharedDirector()->getWinSize();
        auto label = CCLabelBMFont::create("URCLAIM", "bigFont.fnt");
        if (!label) {
            log::error("URCLAIM: could not create launcher button label");
            return true;
        }

        auto button = CCMenuItemSpriteExtra::create(
            label,
            this,
            menu_selector(URCLAIMMenuLayer::onURCLAIM)
        );
        button->setID("urclaim-launcher-button");

        auto menu = CCMenu::create();
        menu->setID("urclaim-launcher-menu");
        menu->addChild(button);
        menu->setPosition({winSize.width - 58.f, winSize.height * 0.55f});
        this->addChild(menu, 100);

        return true;
    }

    void onURCLAIM(CCObject*) {
        FLAlertLayer::create(
            "URCLAIM LAUNCHER",
            "Welcome to URCLAIM.\n\nThis is the first Geode build of the in-game hub. "
            "The launcher button and popup are implemented. AI mod creation, online "
            "accounts, downloads, and loading additional mods are not connected yet.",
            "Close"
        )->show();
    }
};
