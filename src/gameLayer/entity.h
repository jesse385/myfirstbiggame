#pragma once
#include "physics.h"
#include <random>
#include <unordered_map>


struct AssetManager;
struct EntityHolder;

enum EntityType
{
	EntityType_Player = 0,
	EntityType_Slime,
	EntityType_DroppedItem,
};

struct EntityUpdateData
{
	Vector2 playerPosition = {};
	std::ranlux24_base& rng;
	EntityHolder& entityHolder;
	std::uint64_t ownId = 0;
};

struct Entity
{
	PhysicalEntity physics;
	float life = 1;

	Vector2& GetPosition()
	{
		return physics.transform.pos;
	}

	void teleport(Vector2 position)
	{
		physics.Teleport(position);
	}

	virtual void render(AssetManager& assetManager) = 0;

	virtual bool update(float deltaTime, EntityUpdateData entityUpdateData) = 0;

	virtual int getEntityType() = 0;

	virtual float getMaxLife() = 0;

	virtual ~Entity() = default;
};

