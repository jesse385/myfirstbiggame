#include "helpers.h"
#include "gameData.h"
#include "assetManager.h"

Rectangle getTextureAtlas(int x, int y, int cellSizePixelsX, int cellSizePixelsY, bool flipX)
{
	float sizeX = cellSizePixelsX;
	if (flipX) { sizeX *= -1; }
	return shrinkUV(Rectangle{ (float)x * cellSizePixelsX, (float)y * cellSizePixelsY, (float)sizeX, (float)cellSizePixelsY });

}

Rectangle getRectangleForEntity(Transform2D transform, float textureW, float textureH)
{
	Transform2D result = transform;
	result.w = textureW;
	result.h = textureH;

	result.pos.y -= (result.h - transform.h) / 2;
	
	return result.getAABB();
}

Rectangle flipTextureAtlasX(Rectangle r)
{
	r.width = -r.width;
	return r;
}

Rectangle shrinkUV(Rectangle in) //fix texture atlas glitch
{
	float shrink = 0.1;
	in.width -= shrink;
	in.height -= shrink;
	in.x += shrink / 2.f;
	in.y += shrink / 2.f;

	return in;
}

void setPlayerHeartUIAnimation(AssetManager& assetManager, GameData& gameData)
{
	float heartLife = gameData.player.life;
	float w = GetScreenWidth();
	float h = GetScreenHeight();

	Rectangle heartRectangle;

	heartRectangle.height = h * 0.05;
	heartRectangle.width = heartRectangle.height * 5;

	heartRectangle.x = w - heartRectangle.width;
	heartRectangle.y = 0;

	//test drawing area
	//DrawRectangle(heartRectangle.x, heartRectangle.y, heartRectangle.width, heartRectangle.height,
	//	{ 230, 41, 55, 155 });


	for (int i = 0; i < 5; i++)
	{
		const int heartCount = 5;
		const float hpPerHeart = gameData.player.getMaxLife() / static_cast<float>(heartCount);

		float heartWidth = static_cast<float>(assetManager.hearts.width) / 3.0f;
		float heartHeight = static_cast<float>(assetManager.hearts.height);

		for (int i = 0; i < heartCount; i++)
		{
			Rectangle oneHeartRectangle = heartRectangle;
			oneHeartRectangle.width = heartRectangle.height;
			oneHeartRectangle.x += oneHeartRectangle.width * i;

			float remaining = heartLife - (i * hpPerHeart);

			int frame = 2;
			if (remaining >= hpPerHeart)
			{
				frame = 0;
			}
			else if (remaining > 0.0f)
			{
				frame = 1;
			}

			Rectangle sourceRec = { frame * heartWidth,
			0.0f,
			heartWidth,
			heartHeight
			};

			DrawTexturePro(
				assetManager.hearts,
				sourceRec,
				oneHeartRectangle,
				{ 0.0f, 0.0f },
				0.0f,
				WHITE
			);
		}

	}


}
