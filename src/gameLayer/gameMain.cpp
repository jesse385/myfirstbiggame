#include <raylib.h>
#include "gameMain.h"
#include <fstream>
#include <asserts.h>
#include <assetManager.h>
#include <helpers.h>
#include <imgui.h>
#include <rlImGui.h>
#include "worldGeneration.h"



AssetManager assetManager;

bool showImgui = false;

int worldWidth = 800;
int worldHeight = 300;

bool initGame()
{
	
	assetManager.loadAll();
	GenerateWorld(worldWidth, worldHeight, 1234);


	gameData.camera.target = { 100,100 };	//world-space center of view
	gameData.camera.rotation = 0.0f;
	gameData.camera.zoom = 40.0f;

	return true;
}

bool updateGame()
{
	float deltaTime = GetFrameTime();
	if (deltaTime < 0.0f) { deltaTime = 0.0f; }
	if (deltaTime > 1.f / 5) { deltaTime = 1 / 5.f; }
	
	gameData.camera.offset = { GetScreenWidth() / 2.0f, GetScreenHeight() / 2.0f };

	ClearBackground(SKYBLUE);

	if (IsKeyPressed(KEY_F10)) { showImgui = !showImgui; }

#pragma region camera movement
	if (IsKeyDown(KEY_LEFT)) { gameData.camera.target.x -= gameData.cameraSpeed * deltaTime; }
	if (IsKeyDown(KEY_RIGHT)) { gameData.camera.target.x += gameData.cameraSpeed * deltaTime; }
	if (IsKeyDown(KEY_UP)) { gameData.camera.target.y -= gameData.cameraSpeed * deltaTime; }
	if (IsKeyDown(KEY_DOWN)) { gameData.camera.target.y += gameData.cameraSpeed * deltaTime; }

#pragma endregion
	Vector2 worldPos = GetScreenToWorld2D(GetMousePosition(), gameData.camera);
	int blockX = (int)floor(worldPos.x);
	int blockY = (int)floor(worldPos.y);

	if (gameData.creativeSelectedBlock < 0) { gameData.creativeSelectedBlock = 0; }
	if (gameData.creativeSelectedBlock >= ForegroundBlock::BLOCKS_COUNT) { gameData.creativeSelectedBlock = ForegroundBlock::BLOCKS_COUNT - 1; }


	if (!showImgui)
	{
		if (IsMouseButtonDown(MOUSE_BUTTON_LEFT))
		{
			auto b = gameData.foregroundMap.getBlockSafe(blockX, blockY);
			if (b)
			{
				*b = {};
			}
		}
		if (IsMouseButtonDown(MOUSE_BUTTON_RIGHT))
		{
			auto b = gameData.foregroundMap.getBlockSafe(blockX, blockY);
			if (b)
			{
				b->type = gameData.creativeSelectedBlock;
			}
		}
	}
	BeginMode2D(gameData.camera);

	//set screen boundaries to cull Draw
	Vector2 topLeft = GetScreenToWorld2D({ 0.0f,0.0f }, gameData.camera);
	Vector2 bottomRight = GetScreenToWorld2D({ static_cast<float>(GetScreenWidth()), static_cast<float>(GetScreenHeight()) }, gameData.camera);
	int minX = static_cast<int>(std::floor(topLeft.x));
	int maxX = static_cast<int>(std::ceil(bottomRight.x));
	int minY = static_cast<int>(std::floor(topLeft.y));
	int maxY = static_cast<int>(std::ceil(bottomRight.y));
	if (minX < 0) { minX = 0; }
	if (minY < 0) { minY = 0; }
	if (maxX > gameData.foregroundMap.w) { maxX = gameData.foregroundMap.w; }
	if (maxY > gameData.foregroundMap.h) { maxY = gameData.foregroundMap.h; }
	
	//draw background first
	for(int y = minY; y < maxY; y++)
		for (int x = minX; x < maxX; x++)
		{
			auto& b = gameData.backgroundMap.getBlocUnsafe(x, y);
			if (b.backgroundType == BackgroundBlock::air) { continue; }
			float size = 1;
			Rectangle src = getTextureAtlas(b.backgroundType, b.backRow, 32, 32);
			Rectangle dst = { static_cast<float>(x) * size, static_cast<float>(y) * size, size, size };

			DrawTexturePro(
				assetManager.backgroundTextures,
				src,	//source
				dst,	//dest
				{ 0,0 },	//origin (top left corner
				0.0f,	//rotation
				WHITE	//tint

			);
		}
	
	//draw foreground
	for(int y = minY; y < maxY; y++)
		for (int x = minX; x < maxX; x++)
		{
			auto& b = gameData.foregroundMap.getBlocUnsafe(x, y);

			if (b.type == ForegroundBlock::air) { continue; }
			
			float size = 1;			//want to draw blocks at a unit of 1 to simplify math
			
			Rectangle src = getTextureAtlas(b.type, 0, 32, 32);
			Rectangle dst = { static_cast<float>(x) * size, static_cast<float>(y) * size, size, size };
				
			if (b.type == ForegroundBlock::woodLog)
			{
				auto* treeTile = gameData.treeMap.getBlockSafe(x, y);
				int col = treeTile ? treeTile->treeCol : Tree::log;
				int row = treeTile ? treeTile->treeRow : 0;

				float cellW = static_cast<float>(assetManager.treeTextures.width) / 8.0f;
				float cellH = static_cast<float>(assetManager.treeTextures.height) / 4.0f;
				Rectangle src = { col * cellW, row * cellH, cellW, cellH };

				DrawTexturePro(assetManager.treeTextures, src, dst, { 0.0f, 0.0f }, 0.0f, WHITE);
			}
			else
			{
				DrawTexturePro(
					assetManager.textures,
					src,	//source
					dst,	//dest
					{ 0,0 },	//origin (top left corner
					0.0f,	//rotation
					WHITE	//tint

				);
			}
			

		}

	//draw selected blocks
	DrawTexturePro(
		assetManager.frame,
		{ 0,0, (float)assetManager.frame.width, (float)assetManager.frame.height },
		{ (float)blockX, (float)blockY, 1, 1 },
		{ 0,0 },
		0.0f,
		WHITE
	);

	EndMode2D();
	DrawFPS(10, 10);
	

	//imgui sliders
	if(showImgui)
	{
		ImGui::Begin("Camera Controls");
		ImGui::SliderFloat("Zoom", &gameData.camera.zoom, 5.0f, 50.0f);
		ImGui::SliderFloat("Move Speed", &gameData.cameraSpeed, 7.0f, 100.0f);
		if (ImGui::Button("Reset Camera"))
		{
			gameData.camera.zoom = 40.0f;
			gameData.cameraSpeed = 7.0f;
		}

		ImGui::Separator();

		for (int i = 0; i < ForegroundBlock::BLOCKS_COUNT; i++)
		{
			auto atlas = getTextureAtlas(i, 0, 32, 32);
			atlas.x /= assetManager.textures.width;
			atlas.width /= assetManager.textures.width;
			atlas.y /= assetManager.textures.height;
			atlas.height /= assetManager.textures.height;

			ImGui::PushID(i);

			ImTextureID tex = (ImTextureID)(intptr_t)assetManager.textures.id;
			if (ImGui::ImageButton(
				tex, { 35,35 }, { atlas.x,atlas.y },
				{ atlas.x + atlas.width, atlas.y + atlas.height }))
			{
				gameData.creativeSelectedBlock = i;
			}

			ImGui::PopID();

			if (i % 10 != 0)
			{
				ImGui::SameLine();
			}
		}
		ImGui::End();
	}

	return true;
}

void closeGame()
{
}