#include <Geode/Geode.hpp>
#include <Geode/modify/GJGarageLayer.hpp>
#include <Geode/modify/ProfilePage.hpp>

using namespace geode::prelude;

#include "layers/IconSelectLayer.hpp"

$on_mod(Loaded) {
	if (!Mod::get()->getSaveContainer().contains("saved-icons-v2"))
	{
		std::vector<matjson::Value> savedIconsV2;
		auto v = string::split(Mod::get()->getSavedValue<std::string>("saved-icons"), ";");

		for (auto& s : v)
		{
			auto icn = Icon::createIconFromString(s);
			savedIconsV2.push_back(icn->saveToJson());
		}

		Mod::get()->setSavedValue("saved-icons-v2", savedIconsV2);
	}
}

class $modify(GJGarageLayerExt, GJGarageLayer) {

	void onIconSave(CCObject*) {
		IconSelectLayer::create("Icon Kits")->show();
	}

	bool init() {
		if (!GJGarageLayer::init())
			return false;

		auto menu = this->getChildByID("shards-menu");
		if (!menu) return true;

		auto btn = CCMenuItemSpriteExtra::create(
			CCSprite::createWithSpriteFrameName("gj_folderBtn_001.png"),
			this,
			menu_selector(GJGarageLayerExt::onIconSave)
		);
		btn->setID("icon-kit-switcher-btn"_spr);
		menu->addChild(btn);
		menu->updateLayout();

		return true;
	}
};

class $modify(ProfilePageExt, ProfilePage)
{
	void onSteal(CCObject*)
	{
		if (!m_score) return;

		auto icn = Icon::createIconFromScore(m_score);
		auto savedIcons = Mod::get()->getSavedValue<std::vector<matjson::Value>>("saved-icons-v2");
		savedIcons.push_back(icn->saveToJson());
		Mod::get()->setSavedValue("saved-icons-v2", savedIcons);

		geode::Notification::create("Saved Icon to Icon Kit")->show();
	}

	void loadPageFromUserInfo(GJUserScore* p0)
	{
		ProfilePage::loadPageFromUserInfo(p0);

		if (!m_mainLayer) return;

		// уже добавили — не дублируем
		if (m_mainLayer->getChildByIDRecursive("steal-btn"_spr)) return;

		auto winSize = CCDirector::get()->getWinSize();

		// В 2.2091 left-menu может отсутствовать
		auto menu = typeinfo_cast<CCMenu*>(m_mainLayer->getChildByID("left-menu"));
		if (!menu) {
			menu = CCMenu::create();
			menu->setID("left-menu");
			menu->setLayout(
				ColumnLayout::create()
					->setGap(4.f)
					->setAxisAlignment(AxisAlignment::Start)
					->setAxisReverse(true)
			);
			menu->setPosition({(winSize.width / 2) - 197.5f, (winSize.height / 2) + 15.f});
			menu->setContentSize({60.f, 120.f});
			menu->setZOrder(10);
			m_mainLayer->addChild(menu);
		}

		auto btnSpr = CCSprite::createWithSpriteFrameName("GJ_copyBtn_001.png");
		btnSpr->setScale(0.7f);

		auto btn = CCMenuItemSpriteExtra::create(
			btnSpr,
			this,
			menu_selector(ProfilePageExt::onSteal)
		);
		btn->setID("steal-btn"_spr);
		menu->addChild(btn);
		menu->updateLayout();
	}
};
