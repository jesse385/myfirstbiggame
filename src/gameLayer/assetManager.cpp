#include "assetManager.h"
#include "entities/items.h"

void AssetManager::loadAll()
{
	dirt = LoadTexture(RESOURCES_PATH "dirt.png");

	textures = LoadTexture(RESOURCES_PATH "texturesWithBackgroundVersion.png");
	frame = LoadTexture(RESOURCES_PATH "frame.png");
	treeTextures = LoadTexture(RESOURCES_PATH "treetextures.png");
	player = LoadTexture(RESOURCES_PATH "player.png");
	backgroundForest = LoadTexture(RESOURCES_PATH "forestBG.png");
	slime = LoadTexture(RESOURCES_PATH "slime.png");
	items = LoadTexture(RESOURCES_PATH "items.png");

	forestBG = LoadTexture(RESOURCES_PATH "forestBG.png");
	desertBG = LoadTexture(RESOURCES_PATH "desertBG.png");
	snowBG = LoadTexture(RESOURCES_PATH "snowBG.png");
	caveBG = LoadTexture(RESOURCES_PATH "caveBG.png");

	//player ui stuff
	hearts = LoadTexture(RESOURCES_PATH "hearts.png");

	//armor textures ---0 is default
	feetArmor[0] = LoadTexture(RESOURCES_PATH "body/player_feet.png");
	headArmor[0] = LoadTexture(RESOURCES_PATH "body/player_head.png");
	frontArmor[0] = LoadTexture(RESOURCES_PATH "body/player_front.png");
	backArmor[0] = LoadTexture(RESOURCES_PATH "body/player_back.png");

	headArmor[Item::PartyHat] = LoadTexture(RESOURCES_PATH "body/party_hat.png");
	headArmor[Item::Glasses] = LoadTexture(RESOURCES_PATH "body/sunglasses.png");

	feetArmor[Item::Boots_copper] = LoadTexture(RESOURCES_PATH "body/copper_armour_feet.png");
	headArmor[Item::Helmet_copper] = LoadTexture(RESOURCES_PATH "body/copper_armour_head.png");
	frontArmor[Item::Chestplate_copper ] = LoadTexture(RESOURCES_PATH "body/copper_armour_front.png");
	backArmor[Item::Chestplate_copper] = LoadTexture(RESOURCES_PATH "body/copper_armour_back.png");

	feetArmor[Item::Boots_iron] = LoadTexture(RESOURCES_PATH "body/iron_armour_feet.png");
	headArmor[Item::Helmet_iron] = LoadTexture(RESOURCES_PATH "body/iron_armour_head.png");
	frontArmor[Item::Chestplate_iron] = LoadTexture(RESOURCES_PATH "body/iron_armour_front.png");
	backArmor[Item::Chestplate_iron] = LoadTexture(RESOURCES_PATH "body/iron_armour_back.png");

	feetArmor[Item::Boots_gold] = LoadTexture(RESOURCES_PATH "body/gold_armour_feet.png");
	headArmor[Item::Helmet_gold] = LoadTexture(RESOURCES_PATH "body/gold_armour_head.png");
	frontArmor[Item::Chestplate_gold] = LoadTexture(RESOURCES_PATH "body/gold_armour_front.png");
	backArmor[Item::Chestplate_gold] = LoadTexture(RESOURCES_PATH "body/gold_armour_back.png");

	feetArmor[Item::Boots_BlueRuby] = LoadTexture(RESOURCES_PATH "body/ice_armour_feet.png");
	headArmor[Item::Helmet_BlueRuby] = LoadTexture(RESOURCES_PATH "body/ice_armour_head.png");
	frontArmor[Item::Chestplate_BlueRuby] = LoadTexture(RESOURCES_PATH "body/ice_armour_front.png");
	backArmor[Item::Chestplate_BlueRuby] = LoadTexture(RESOURCES_PATH "body/ice_armour_back.png");
	
}

Texture2D AssetManager::getHeadTexture(int item)
{
	auto found = headArmor.find(item);
	if (found != headArmor.end())
	{
		if (found->second.id == 0)
		{
			return headArmor[0];
		}
		return found->second;
	}
	return headArmor[0];
}

Texture2D AssetManager::getBackTexture(int item)
{
	auto found = backArmor.find(item);
	if (found != backArmor.end())
	{
		if (found->second.id == 0)
		{
			return backArmor[0];
		}
		return found->second;
	}
	return backArmor[0];
}

Texture2D AssetManager::getFeetTexture(int item)
{
	auto found = feetArmor.find(item);
	if (found != feetArmor.end())
	{
		if (found->second.id == 0)
		{
			return feetArmor[0];
		}
		return found->second;
	}
	return feetArmor[0];
}

Texture2D AssetManager::getFrontTexture(int item)
{
	auto found = frontArmor.find(item);
	if (found != frontArmor.end())
	{
		if (found->second.id == 0)
		{
			return frontArmor[0];
		}
		return found->second;
	}
	return frontArmor[0];
}
