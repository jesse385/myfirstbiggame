#include <raylib.h>
#include "gameMain.h"
#include <fstream>
#include <asserts.h>
#include <assetManager.h>
#include <gameMap.h>
#include <helpers.h>


struct GameData
{
	GameMap gameMap;
	Camera2D camera;

}gameData;

AssetManager assetManager;

bool initGame()
{
	
	assetManager.loadAll();


	gameData.gameMap.create(30, 30);
	for(int y = 0; y < gameData.gameMap.h; y++)
		for (int x = 0; x < gameData.gameMap.w; x++)
		{
			float s = (std::sin(x) + 1.f) /2.f;
			float s2 = (std::sin(x * 0.5) + 1.f) / 2.f;
			if (gameData.gameMap.h - (gameData.gameMap.h * 0.3 * s) - gameData.gameMap.h * 0.5 - (gameData.gameMap.h * 0.2 * s2) < y)
			{
				gameData.gameMap.getBlocUnsafe(x, y).type = Block::dirt;

			}
			else { gameData.gameMap.getBlocUnsafe(x, y).type = Block::air; }
		}
	

	gameData.camera.target = { 0,0 };	//world-space center of view
	gameData.camera.rotation = 0.0f;
	gameData.camera.zoom = 40.0f;

	return true;
}

bool updateGame()
{
	float deltaTime = GetFrameTime();
	if (deltaTime > 1.f / 5) { deltaTime = 1 / 5.f; }
	
	gameData.camera.offset = { GetScreenWidth() / 2.0f, GetScreenHeight() / 2.0f };

#pragma region camera movement
	if (IsKeyDown(KEY_LEFT)) { gameData.camera.target.x -= 7.f * deltaTime; }
	if (IsKeyDown(KEY_RIGHT)) { gameData.camera.target.x += 7.f * deltaTime; }
	if (IsKeyDown(KEY_UP)) { gameData.camera.target.y -= 7.f * deltaTime; }
	if (IsKeyDown(KEY_DOWN)) { gameData.camera.target.y += 7.f * deltaTime; }

#pragma endregion

	ClearBackground(SKYBLUE);

	BeginMode2D(gameData.camera);

	for(int y = 0; y <gameData.gameMap.h; y++)
		for (int x = 0; x < gameData.gameMap.w; x++)
		{
			auto& b = gameData.gameMap.getBlocUnsafe(x, y);

			if (b.type != Block::air)
			{
				float size = 1;			//want to draw blocks at a unit of 1 to simplify math

				DrawTexturePro(
					assetManager.textures,
					getTextureAtlas(b.type,0,32,32),	//source
					{(float)x, (float)y, size, size},	//dest
					{ 0,0 },	//origin (top left corner
					0.0f,	//rotation
					WHITE	//tint

				);
			}

		}

	EndMode2D();

	return true;
}

void closeGame()
{

}