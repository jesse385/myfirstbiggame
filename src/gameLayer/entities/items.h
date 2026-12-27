#pragma once
#include "blocks.h"
#include <raylib.h>

struct AssetManager;

bool isItem(int type);
bool isBlock(int type);

struct Item
{

	enum 
	{
		Pickaxe_wood = Block::BLOCKS_COUNT,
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
		PartyHat,
		Glasses,
		Chestplate_BlueRuby,
		Helmet_BlueRuby,
		Boots_BlueRuby,

		LAST_ITEM,

	};
	int type = 0;
	int count = 1;

	bool isItem()
	{
		return ::isItem(type);
	}
	bool isBlock()
	{
		return ::isBlock(type);
	}
	int makeStackSize()
	{
		//if (istool()) return 1;
		return 99;
	}
};


Texture getTextureForItemType(int itemType, AssetManager& assetManager);
Rectangle getTextureCoordinatesForItemType(int itemType);