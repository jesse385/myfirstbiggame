#include "player.h"
#include "assetManager.h"
#include <helpers.h>

void Player::render(AssetManager& assetManager)
{
	auto aabb = physics.transform.getAABB();

	/* old version
	DrawTexturePro(
		assetManager.player,
		{ 0,0,(float)assetManager.player.width, (float)assetManager.player.height },
		aabb,
		{ 0,0 },
		0.0f,
		WHITE
	);
	*/

	auto textureUV = getTextureAtlas(animations.positionX, animations.positionY, 32, 64, animations.movingLeft);
	

	DrawTexturePro(
		assetManager.getBackTexture(armorChest),
		textureUV,
		aabb,	//dest
		{ 0,0 }, //origin
		0.0f, //rotation
		WHITE //tint
	);

	DrawTexturePro(
		assetManager.getFeetTexture(armorLegs),
		textureUV,
		aabb,	//dest
		{ 0,0 }, //origin
		0.0f, //rotation
		WHITE //tint
	);

	DrawTexturePro(
		assetManager.getHeadTexture(armorHead),
		textureUV,
		aabb,	//dest
		{ 0,0 }, //origin
		0.0f, //rotation
		WHITE //tint
	);

	DrawTexturePro(
		assetManager.getFrontTexture(armorChest),
		textureUV,
		aabb,	//dest
		{ 0,0 }, //origin
		0.0f, //rotation
		WHITE //tint
	);


}

bool Player::update(float deltaTime, EntityUpdateData entityUpdateData)
{

	return true;
}