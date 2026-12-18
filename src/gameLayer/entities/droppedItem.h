#pragma once
#include "physics.h"
#include <raylib.h>
#include <random>
#include "entity.h"

struct AssetManager;

struct DroppedItem : public Entity
{
	DroppedItem()
	{
		physics.transform.w = 0.8f;
		physics.transform.h = 0.8f;

	}

	enum DroppedItemType
	{
		Pickaxe_wood = 0,
		Axe_wood,
		Hammer_wood,
		Pickaxe_stone,
		Axe_stone,
		Hammer_stone,
		Pickaxe_copper,
		Axe_copper,
		Hammer_copper,
		Pickaxe_iron,
		Axe_iron,
		Hammer_iron,
		Pickaxe_gold,
		Axe_gold,
		Hammer_gold,
		Slime,
		Ingot_copper,
		Ingot_iron,
		Ingot_gold,
		Sword_wood,
		Sword_stone,
		Sword_copper,
		Sword_iron,
		Sword_gold,
		Ruby,
		Spear_copper,
		Spear_iron,
		Spear_gold,
		Ruby_blue,
		Spear_RubyBlue,
		HealthPotion,
		Apple,
		Scroll,
		Book,
		Bone,
		Star_iron,
		Knife_copper,
		Knife_iron,
		Knife_RubyBlue,
		Chestplate_copper,
		Helmet_copper,
		Boots_copper,
		Chestplate_iron,
		Helmet_iron,
		Boots_iron,
		Chestplate_gold,
		Helmet_gold,
		Boots_gold,
		SpecialPotion,
		Glasses,
		Chestplate_BlueRuby,
		Helmet_BlueRuby,
		Boots_BlueRuby,



	};

	int itemType = 0;
	int itemCounter = 1;
	bool isBlock = false;



	void render(AssetManager& assetManager) override;

	bool update(float deltaTime, EntityUpdateData entityUpdateData) override;

	int getEntityType() override { return EntityType_DroppedItem; }

	float getMaxLife() { return 1.f; };

};