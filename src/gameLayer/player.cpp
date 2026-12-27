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
	
	if (heldItem)
	{
		textureUV = getTextureAtlas(animations.positionX, animations.positionY + 3, 32, 64, animations.movingLeft);
	}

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

	if (heldItem)
	{
		Texture texture = getTextureForItemType(heldItem, assetManager);
		Rectangle textureUVItem = getTextureCoordinatesForItemType(heldItem);
		auto pos = aabb;


		//if is block
		if (heldItem < Block::BLOCKS_COUNT)
		{
			pos.width = 0.4;
			pos.height = 0.4;
			if (animations.movingLeft)
			{
				pos.y += 0.5;
				pos.x -= 0.2;
			}
			else
			{
				pos.y += 0.5;
				pos.x -= 0.6;
			}
		}
		else
		{
			pos.width = 1;
			pos.height = 1;
			if (animations.movingLeft)
			{
				pos.y += 0.1;
				pos.x -= 0.7;
				textureUVItem = flipTextureAtlasX(textureUVItem);
			}
			else
			{
				pos.y += 0.1;
				pos.x += 0.5;
			}
		}

		DrawTexturePro(
			texture,
			textureUVItem,
			pos,
			{ 0,0 },
			0.0f,
			WHITE
		);
	}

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

Json Player::formatToJson()
{
	Json j;
	addCommonEntityStuffToJson(j);

	//adding more data:
	//j["key"] = data;

	return j;
}

bool Player::loadFromJson(Json& j)
{
	*this = {};
	bool rez = loadCommonEntityStuffFromJson(j);

	setColliderSize();

	return rez;
}
