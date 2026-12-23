#include "player.h"
#include "assetmanager.h"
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
		assetManager.playerBack,
		textureUV,
		aabb,	//dest
		{ 0,0 }, //origin
		0.0f, //rotation
		WHITE //tint
	);

	DrawTexturePro(
		assetManager.playerFeet,
		textureUV,
		aabb,	//dest
		{ 0,0 }, //origin
		0.0f, //rotation
		WHITE //tint
	);

	DrawTexturePro(
		assetManager.playerHead,
		textureUV,
		aabb,	//dest
		{ 0,0 }, //origin
		0.0f, //rotation
		WHITE //tint
	);

	DrawTexturePro(
		assetManager.playerFront,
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