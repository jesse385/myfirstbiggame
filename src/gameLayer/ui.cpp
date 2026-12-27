#include "gameData.h"
#include "assetManager.h"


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