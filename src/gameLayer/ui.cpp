#include "gameData.h"
#include "assetManager.h"
#include "ui.h"


Rectangle placeRectangleTopRightCorner(Rectangle r, float w)
{
	r.x = w - r.width;
	r.y = 0;
	return r;
}

Rectangle placeRectangleTopLeftCorner(Rectangle r, float w)
{
	r.x = 0;
	r.y = 0;
	return r;
}

Rectangle placeRectangleBottomRightCorner(Rectangle r, float w, float h)
{
	r.x = w - r.width;
	r.y = h - r.height;
	return r;
}

Rectangle placeRectangleBottomLeftCorner(Rectangle r, float w, float h)
{
	r.x = 0;
	r.y = h - r.height;
	return r;
}

Rectangle placeRectangleCenter(Rectangle r, float w, float h)
{
	r.x = (w - r.width) / 2.0f;
	r.y = (h - r.height) / 2.0f;
	return r;
}

Rectangle placeRectangleCenterTop(Rectangle r, float w)
{
	r.x = (w - r.width) / 2.0f;
	r.y = 0;
	return r;
}

Rectangle placeRectangleCenterBottom(Rectangle r, float w, float h)
{
	r.x = (w - r.width) / 2.0f;
	r.y = h - r.height;
	return r;
}

Rectangle placeRectangleCenterLeft(Rectangle r, float h)
{
	r.x = 0;
	r.y = (h - r.height) / 2.0f;
	return r;
}

Rectangle placeRectangleCenterRight(Rectangle r, float w, float h)
{
	r.x = w - r.width;
	r.y = (h - r.height) / 2.0f;
	return r;
}

Rectangle enlargeRectanglePixels(Rectangle r, float pixelsX, float pixelsY)
{
	r.width += pixelsX;
	r.height += pixelsY;

	r.x -= pixelsX / 2.f;
	r.y -= pixelsY / 2.f;


	return r;
}

Rectangle shrinkRectanglePercentage(Rectangle r, float percentageX, float percentageY)
{
	float shrinkX = r.width * percentageX;
	float shrinkY = r.height * percentageY;

	r.width -= shrinkX;
	r.height -= shrinkY;

	r.x += shrinkX / 2.f;
	r.y += shrinkY / 2.f;
	return r;
}


void setPlayerHeartUIAnimation(AssetManager& assetManager, GameData& gameData)
{
	float heartLife = gameData.player.life;
	float w = GetScreenWidth();
	float h = GetScreenHeight();

	Rectangle heartRectangle;

	heartRectangle.height = h * 0.05;
	heartRectangle.width = heartRectangle.height * 5;

	heartRectangle = placeRectangleTopRightCorner(heartRectangle, w);
	//heartRectangle.x = w - heartRectangle.width;
	//heartRectangle.y = 0;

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