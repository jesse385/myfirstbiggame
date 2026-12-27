#pragma once

#include "physics.h"
#include <raylib.h>
#include <entity.h>
#include "entityAnimation.h"
#include "entities/items.h"

struct AssetManager;

struct Player : public Entity
{
	Player()
	{
		setColliderSize();
		life = getMaxLife();
	}

	EntityAnimation animations;

	Vector2& GetPosition()
	{
		return physics.transform.pos;
	}

	void render(AssetManager& assetManager);

	int getEntityType() { return EntityType_Player; }

	bool update(float deltaTime, EntityUpdateData entityUpdateData);

	float getMaxLife() { return 10; };

	void setColliderSize() {
		physics.transform.w = 0.9f;
		physics.transform.h = 1.6f;
	}

	int armorHead = Item::PartyHat;
	int armorChest = Item::Chestplate_gold;
	int armorLegs = Item::Boots_BlueRuby;
	int heldItem = Item::Sword_gold;

	Json formatToJson();
	bool loadFromJson(Json& j);
};