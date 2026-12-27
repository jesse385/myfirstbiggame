#pragma once

#include "physics.h"
#include <raylib.h>
#include <random>
#include <entityAnimation.h>
#include <entity.h>
#include "droppedItem.h"

struct AssetManager;

struct Slime : Entity
{
	Slime()
	{
		setColliderSize();
		life = getMaxLife();
	}

	EntityAnimation animation;
	Vector2& GetPosition()
	{
		return physics.transform.pos;
	}


	void render(AssetManager& assetManager) override;

	bool update(float deltaTime, EntityUpdateData entityUpdateData) override;

	int getEntityType() override { return EntityType_Slime; }

	float getMaxLife() { return 10; };
	
	void setColliderSize()
	{
		physics.transform.w = 0.8f;
		physics.transform.h = 0.8f;
	}


	enum
	{
		STATE_WONDERING = 0,
		STATE_CHASING,
	};

	int currentState = STATE_WONDERING;
	float changeStateTimer = 1;
	float jumpTimer = 5;
	float moveSpeed = 0; //also represents direction

	Json formatToJson();
	bool loadFromJson(Json& json);
};