#include "slime.h"
#include <assetManager.h>
#include "helpers.h"
#include <randomStuff.h>
#include "droppedItem.h"


void Slime::render(AssetManager& assetManager)
{
	
	auto aabb = getRectangleForEntity(physics.transform, 1, 1);

	DrawTexturePro(
		assetManager.slime,
		getTextureAtlas(animation.positionX, animation.positionY, 32, 32),
		aabb,
		{ 0,0 },
		0.0f,
		WHITE
	);

}

bool Slime::update(float deltaTime, EntityUpdateData entityUpdateData) 
{
	changeStateTimer -= deltaTime;

	if (changeStateTimer < 0)
	{
		changeStateTimer = getRandomFloat(entityUpdateData.rng, 1, 7);
		float distanceToPlayer = Vector2Distance(entityUpdateData.playerPosition, GetPosition());

		if (distanceToPlayer < 20)
		{
			if (getRandomChance(entityUpdateData.rng, 0.8))
			{
				currentState = STATE_CHASING;
			}
			else
			{
				currentState = STATE_WONDERING;
			}

		}
		else
		{
			currentState = STATE_WONDERING;
		}
	}

	if (physics.downTouch)
	{
		moveSpeed = 0;
		animation.setAnimation(0); //staying
	}
	else
	{
		animation.setAnimation(1); //in air
	}
	jumpTimer -= deltaTime;

	switch (currentState)
	{

		case STATE_WONDERING:
		{
			if (jumpTimer < 0)
			{
				jumpTimer = getRandomFloat(entityUpdateData.rng, 3, 12);

				physics.Jump(10);
				moveSpeed = getRandomFloat(entityUpdateData.rng, -7, 7);

			}
		}
		break;

		case STATE_CHASING:
		{
			if (jumpTimer < 0)
			{
				jumpTimer = getRandomFloat(entityUpdateData.rng, 2, 7);
				physics.Jump(10);

				if (entityUpdateData.playerPosition.x > GetPosition().x)
				{
					moveSpeed = getRandomFloat(entityUpdateData.rng, 1, 7);

				}
				else
				{
					moveSpeed = -getRandomFloat(entityUpdateData.rng, 1, 7);
				}

			}
		}
	}

	if (moveSpeed)
	{
		GetPosition().x += deltaTime * moveSpeed;
	}

	animation.update(deltaTime, 0.08, 7);

	return true;
}

void Slime::dropSime(float life, AssetManager& assetManager)
{
	if (life <= 0)
	{
		auto aabb = getRectangleForEntity(physics.transform, 1, 1);
		auto slime = DroppedItem::Slime;

		DrawTexturePro(
			assetManager.items,
			getTextureAtlas(slime, 0, 32, 32),
			aabb,
			{ 0,0 },
			0.0f,
			WHITE
		);
	}
}
