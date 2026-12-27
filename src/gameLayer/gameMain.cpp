#include <raylib.h>
#include "gameMain.h"
#include <fstream>
#include <asserts.h>
#include <assetManager.h>
#include <helpers.h>
#include <imgui.h>
#include <rlImGui.h>
#include "worldGeneration.h"
#include "gameData.h"
#include "entities/droppedItem.h"
#include "entities/items.h"
#include "settings.h"
#include "audio.h"
#include "save.h"
#include "saveMap.h"
#include "ui.h"

//helper function
void spawnSlime(Vector2 position)
{
	Slime slime;
	slime.physics.Teleport(position);
	auto id = gameData.entities.idHolder.getEntityIdAndIncrement();
	gameData.entities.entities[id] = std::make_unique<Slime>(slime);
}

//helper function droppeditems
void spawnDroppedItem(Vector2 position, int type, bool isBlock = true)
{
	
	DroppedItem droppedItem;
	droppedItem.teleport(position);
	droppedItem.itemType = type;
	droppedItem.isBlock = isBlock;
	auto id = gameData.entities.idHolder.getEntityIdAndIncrement();
	gameData.entities.entities[id] = (std::make_unique<DroppedItem>(droppedItem));
}

Rectangle getInventoryRectangle(float w, float h)
{
	Rectangle inventoryRectangle;
	inventoryRectangle.height = h * 0.30;
	inventoryRectangle.width = inventoryRectangle.height * 3;

	inventoryRectangle = placeRectangleTopLeftCorner(inventoryRectangle, w);

	inventoryRectangle.x += w * 0.01;
	inventoryRectangle.y += h * 0.01;
	return inventoryRectangle;
}

WorldMaps maps{
	gameData.foregroundMap,
	gameData.backgroundMap,
	gameData.treeMap
};

AssetManager assetManager;

bool showImgui = false;
bool creative = false;
bool playerTest = false;
bool entitySurvival = true;
int currentMusic = -1;

int worldWidth = 800;
int worldHeight = 300;

bool initGame()
{
	
	Audio::init();
	assetManager.loadAll();
	loadSettings();
	GenerateWorld(worldWidth, worldHeight, 5555);


	gameData.camera.target = { 100,100 };	//world-space center of view
	gameData.camera.rotation = 0.0f;
	gameData.camera.zoom = 40.0f;

	//test player
	gameData.player.physics.Teleport({ 20,60 });
	gameData.player.physics.transform.w = 0.9f;
	gameData.player.physics.transform.h = 1.8f;
	//end test
	spawnSlime({ 18,60 });

	return true;
}

bool updateGame()
{
	Audio::update();
	updateSettings();

	float deltaTime = GetFrameTime();
	if (deltaTime < 0.0f) { deltaTime = 0.0f; }
	if (deltaTime > 1.f / 5) { deltaTime = 1 / 5.f; }
	
	gameData.camera.offset = { GetScreenWidth() / 2.0f, GetScreenHeight() / 2.0f };

	ClearBackground(SKYBLUE);

	if (IsKeyPressed(KEY_F10)) { showImgui = !showImgui; }

#pragma region camera movement
	/*
	if (IsKeyDown(KEY_LEFT)) { gameData.camera.target.x -= gameData.cameraSpeed * deltaTime; }
	if (IsKeyDown(KEY_RIGHT)) { gameData.camera.target.x += gameData.cameraSpeed * deltaTime; }
	if (IsKeyDown(KEY_UP)) { gameData.camera.target.y -= gameData.cameraSpeed * deltaTime; }
	if (IsKeyDown(KEY_DOWN)) { gameData.camera.target.y += gameData.cameraSpeed * deltaTime; }
	*/
	//player
	static float CAMERA_SPEED = 10;
	{
		bool moving = 0;
		bool falling = 0;
		int jump = 30;
		if (IsKeyDown(KEY_A)) { gameData.player.physics.transform.pos.x -= CAMERA_SPEED * GetFrameTime(); moving = true; gameData.player.animations.movingLeft = true; }
		if (IsKeyDown(KEY_D)) { gameData.player.physics.transform.pos.x += CAMERA_SPEED * GetFrameTime(); moving = true; gameData.player.animations.movingLeft = false;}
		if (creative)
		{
			if (IsKeyDown(KEY_W)) { gameData.player.physics.transform.pos.y -= CAMERA_SPEED * GetFrameTime(); moving = true; }
			if (IsKeyDown(KEY_S)) { gameData.player.physics.transform.pos.y += CAMERA_SPEED * GetFrameTime(); moving = true; }

		};
		if (IsKeyPressed(KEY_SPACE)) { gameData.player.physics.PlayerJump(12.0f, gameData.player.GetPosition().y, gameData.player.physics.transform.h, worldHeight); }
		if (gameData.player.physics.downTouch)
		{
			falling = 0;
		}
		else
		{
			falling = 1;
		}

		if (falling)
		{
			gameData.player.animations.setAnimation(2);
		}
		else if (moving)
		{
			gameData.player.animations.setAnimation(1);
		}
		else
		{
			gameData.player.animations.setAnimation(0);
		}

		gameData.player.animations.update(deltaTime, 0.08, 7);

	}

#pragma endregion

#pragma region entities

	bool insideInventoryMenu = 0;
	Rectangle inventoryRectangle = getInventoryRectangle(GetScreenWidth(), GetScreenHeight());
	if (gameData.insideInventory && CheckCollisionPointRec(GetMousePosition(), inventoryRectangle))
	{
		insideInventoryMenu = true;
	}

	//lamba update entity function
	auto updateEntityPhysics = [&](Entity& entity, bool applyGravity = true)
		{
			if (applyGravity) { entity.physics.ApplyGravity(); }
			entity.physics.UpdateForces(deltaTime);
			entity.physics.ResolveConstraints(gameData.foregroundMap);
			entity.physics.UpdateFinal();
		};
	//update player physics
	updateEntityPhysics(gameData.player, !creative);
	
	gameData.camera.target = gameData.player.GetPosition();
	Vector2 playerPos = gameData.player.GetPosition();
	//clamp camera
	{
		float zoom = gameData.camera.zoom;
		float screenWidth = GetScreenWidth();
		float screenHeight = GetScreenHeight();

		float halfViewWidth = (screenWidth * 0.5f / zoom);
		float halfViewHeight = (screenHeight * 0.5f / zoom);
		
		float minX = halfViewWidth;
		float maxX = gameData.foregroundMap.w - halfViewWidth;
		float minY = halfViewHeight;
		float maxY = gameData.foregroundMap.h - halfViewHeight;

		gameData.camera.target.x = Clamp(gameData.camera.target.x, minX, maxX);
		gameData.camera.target.y = Clamp(gameData.camera.target.y, minY, maxY);


	}

	//update entities
	std::ranlux24_base rng(std::random_device{}());
	for (auto it = gameData.entities.entities.begin(); it != gameData.entities.entities.end();)
	{
		EntityUpdateData updateData
		{
			gameData.player.GetPosition(),
			rng,
			gameData.entities,
			it->first
		};

		bool shouldKill = false;
		if (!it->second->update(deltaTime, updateData) || it->second->life <= 0)
		{
			shouldKill = true;
		}
		if (shouldKill)
		{
			//erase returns next valid iterator
			if (it->second->getEntityType() == EntityType_Slime)
			{
				Vector2 dropPos = it->second->GetPosition();
				spawnDroppedItem(dropPos, Item::Slime, false);
			}
			it = gameData.entities.entities.erase(it);
			

		}
		else
		{
			updateEntityPhysics(*it->second, true);

			++it;
		}

	}
	
	

#pragma endregion

	Vector2 worldPos = GetScreenToWorld2D(GetMousePosition(), gameData.camera);
	int blockX = (int)floor(worldPos.x);
	int blockY = (int)floor(worldPos.y);

	if (gameData.creativeSelectedBlock < 0) { gameData.creativeSelectedBlock = 0; }
	if (gameData.creativeSelectedBlock >= Block::BLOCKS_COUNT) { gameData.creativeSelectedBlock = Block::BLOCKS_COUNT - 1; }
	if (IsKeyDown(KEY_LEFT_CONTROL) && IsMouseButtonDown(MOUSE_BUTTON_RIGHT)) { creative = true; gameData.creativeSelectedBlock = gameData.foregroundMap.getBlockSafe(blockX, blockY)->type; }

	if (showImgui)
	{
		if (IsKeyPressed(KEY_ONE)) { gameData.selectionStart = Vector2{ (float)blockX,(float)blockY }; }
		if (IsKeyPressed(KEY_TWO)) { gameData.selectionEnd = Vector2{ (float)blockX,(float)blockY }; }
		if (IsKeyPressed(KEY_THREE)) { gameData.copyStructure.pasteIntoMap(gameData.foregroundMap, Vector2{ (float)blockX,(float)blockY }); }
		
		if (gameData.selectionStart.x > gameData.selectionEnd.x)
		{
			std::swap(gameData.selectionStart.x, gameData.selectionEnd.x);
		}
		if (gameData.selectionStart.y > gameData.selectionEnd.y)
		{
			std::swap(gameData.selectionStart.y, gameData.selectionEnd.y);
		}

	}

	//Player Mouse input
	const float maxReach = 20.0f;
	float distSq = Vector2DistanceSqr(playerPos, worldPos);
	bool inReach = distSq <= (maxReach * maxReach);
	if (!showImgui)
	{
		bool clickedSlime = false;
		if(!insideInventoryMenu)
		if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT) && inReach)
		{

			for (auto& [id, e] : gameData.entities.entities)
			{
				if (!e) continue;
				if (e->getEntityType() == !EntityType_Slime)continue;
				Rectangle bounds = e->physics.transform.getAABB();
				if (CheckCollisionPointRec(worldPos, bounds))
				{
					e->life -= 3.0f;
					clickedSlime = true;
					break;
				}

			}
		
		}
		if(!insideInventoryMenu)
		if (IsMouseButtonDown(MOUSE_BUTTON_LEFT) && !clickedSlime && inReach)
		{
			auto b = gameData.foregroundMap.getBlockSafe(blockX, blockY);
			if (b)
			{
				if (b->type)
				{
					spawnDroppedItem({ (float)blockX + 0.5f, (float)blockY + 0.5f }, b->type);
					//Audio::playSound(Audio::breakBlock);

				}
				*b = {};
			}

		}
		if (!insideInventoryMenu)
		if (IsMouseButtonPressed(MOUSE_BUTTON_RIGHT))
		{
			auto b = gameData.foregroundMap.getBlockSafe(blockX, blockY);
			if (b)
			{
				b->type = gameData.creativeSelectedBlock;
			}
		}

		if (IsKeyPressed(KEY_TAB))
		{
			gameData.insideInventory = !gameData.insideInventory;
		}
	}

	//background
	{
		int backgroundType = DrawBackground::forest;
		int desiredMusic = Audio::musicForest;
		const Vector2 playerPos = gameData.player.GetPosition();
		bool inDesert = playerPos.x > gameData.foregroundMap.desertStart &&
			playerPos.x < gameData.foregroundMap.desertEnd;
		if (inDesert)
		{
			backgroundType = DrawBackground::desert;
			desiredMusic = Audio::musicDesert;
		}
		if (playerPos.y > 130)
		{
			backgroundType = DrawBackground::cave;
			desiredMusic = Audio::musicCave;
		}
		if (desiredMusic != currentMusic)
		{
			Audio::stopAllMusic();
			Audio::playMusic(desiredMusic);
			currentMusic = desiredMusic;
		}
		gameData.background.setBackground(backgroundType);

		gameData.background.draw(deltaTime, assetManager, gameData.camera, { (float)gameData.foregroundMap.w, (float)gameData.foregroundMap.h });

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
			if (b.type == Block::air) { continue; }
			float size = 1;
			Rectangle src = getTextureAtlas(b.type, b.Row, 32, 32);
			Rectangle dst = { static_cast<float>(x) * size, static_cast<float>(y) * size, size, size };

			DrawTexturePro(
				assetManager.textures,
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

			if (b.type == Block::air) { continue; }
			
			float size = 1;			//want to draw blocks at a unit of 1 to simplify math
			
			Rectangle src = getTextureAtlas(b.type, 0, 32, 32);
			Rectangle dst = { static_cast<float>(x) * size, static_cast<float>(y) * size, size, size };
				
			if (b.type == Block::woodLog)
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
	if (!insideInventoryMenu && creative && gameData.creativeSelectedBlock != Block::air)
	{
		float size = 1.0f;
		Rectangle src = getTextureAtlas(gameData.creativeSelectedBlock, 0, 32, 32);
		Rectangle dst = { static_cast<float>(blockX) * size, static_cast<float>(blockY) * size, size, size };
		
		DrawTexturePro(
			assetManager.textures,
			src,
			dst,
			{ 0,0 },
			0.0f,
			Fade (WHITE, 0.8f)
		);
		DrawTexturePro(
			assetManager.frame,
			{ 0,0, (float)assetManager.frame.width, (float)assetManager.frame.height },
			{ (float)blockX, (float)blockY, 1, 1 },
			{ 0,0 },
			0.0f,
			YELLOW
		);
	}
	else
	{
		DrawTexturePro(
			assetManager.frame,
			{ 0,0, (float)assetManager.frame.width, (float)assetManager.frame.height },
			{ (float)blockX, (float)blockY, 1, 1 },
			{ 0,0 },
			0.0f,
			WHITE
		);
	}

	if (showImgui)
	{
		Rectangle rect;
		rect.x = gameData.selectionStart.x;
		rect.y = gameData.selectionStart.y;
		rect.width = gameData.selectionEnd.x - gameData.selectionStart.x;
		rect.height = gameData.selectionEnd.y - gameData.selectionStart.y;

		rect.width++;
		rect.height++;

		DrawRectangleLinesEx(rect, 0.1, { 20,101,250,145 });
	}

	//point intersect test
	/*
	Transform2D test;
	test.pos = { 20.5, 120.5 };
	test.w = 1;
	test.h = 1;

	if (test.intersectPoint(worldPos))
	{
		DrawRectangleLinesEx(test.getAABB(), 0.1, GREEN);
	}
	else
	{
		DrawRectangleLinesEx(test.getAABB(), 0.1, BLUE);
	}
	*/
	//end test
	
	//draw entities
	for (auto& e : gameData.entities.entities)
	{
		e.second->render(assetManager);
	}

	//test player
	/*
	Transform2D playerSprite = gameData.player.physics.transform;
	playerSprite.w = 1;
	playerSprite.h = 2;
	playerSprite.pos.y -= (playerSprite.h - gameData.player.physics.transform.h) / 2;
	DrawTexturePro(
		assetManager.player,
		{ 0,0,(float)assetManager.player.width, (float)assetManager.player.height },
		playerSprite.getAABB(), //dest
		{ 0,0 }, //origin (top left corner
		0.0f,
		WHITE //tint
	);
	*/
	gameData.player.render(assetManager);
	DrawRectangleLinesEx(gameData.player.physics.transform.getAABB(), 0.1, { 20,101,250,120 });

	EndMode2D();
	DrawFPS(10, 10);
	
#pragma region ui
	//ui- life hearts
	{
		float w = GetScreenWidth();
		float h = GetScreenHeight();

		setPlayerHeartUIAnimation(assetManager, gameData);
		if (gameData.insideInventory)
		{
			Rectangle inventoryRectangle = getInventoryRectangle(w,h);

			//keep inventory from being bigger than screen width
			//float maxWidth = w * 0.9;
			//if (inventoryRectangle.width > maxWidth)
			//{
			//	float scaleFactor = maxWidth / inventoryRectangle.width;
			//	inventoryRectangle.height *= scaleFactor;
			//	inventoryRectangle.width *= scaleFactor;
			//}

			DrawRectangle(inventoryRectangle.x, inventoryRectangle.y,
				inventoryRectangle.width,
				inventoryRectangle.height,
				{ 100,100,100,100 });

			inventoryRectangle = shrinkRectanglePercentage(inventoryRectangle, 0.01, 0.01);
			
			//small boxes
			Rectangle oneCellRectangle;
			oneCellRectangle.height = inventoryRectangle.height / 3;
			oneCellRectangle.width = inventoryRectangle.height / 3;
			oneCellRectangle.x = inventoryRectangle.x;
			oneCellRectangle.y = inventoryRectangle.y;

			for (int i = 0; i < 9; i++)
			for(int j = 0; j < 3; j++)
			{

				Rectangle r = oneCellRectangle;
				r.x += i * oneCellRectangle.width;
				r.y += j * oneCellRectangle.height;

				r = shrinkRectanglePercentage(r, 0.1, 0.1);

				if (CheckCollisionPointRec(GetMousePosition(), r))
				{
					DrawTexturePro(
						assetManager.frame,
						{ 0,0,(float)assetManager.frame.width, (float)assetManager.frame.height },
						r,
						{ 0,0 },
						0.0f,
						{ 220,250,220,250 }
					);
				}
				else
				{

					DrawTexturePro(
						assetManager.frame,
						{ 0,0,(float)assetManager.frame.width, (float)assetManager.frame.height },
						r,
						{ 0,0 },
						0.0f,
						{ 180, 180, 200, 240 }
						);
				}


			}
		
		}
	
	
	}

#pragma endregion

	//imgui sliders---------------------------------------------------
	if(showImgui)
	{
		ImGui::Begin("Camera Controls");
		ImGui::SliderFloat("Zoom", &gameData.camera.zoom, 5.0f, 60.0f);
		ImGui::SliderFloat("Move Speed", &CAMERA_SPEED, 7.0f, 100.0f);
		
		ImGui::Checkbox("Creative", &creative);
		
		if (ImGui::Button("Hurt Player"))
		{
			gameData.player.life -= 1;
		}
		

		//test if we can hurt slime
		if (ImGui::Button("Hurt a slime"))
		{
			for (auto& e : gameData.entities.entities)
			{
				if (e.second->getEntityType() == EntityType_Slime)
				{
					e.second->life -= 3;
					break;
				}

			}

		}

		if (ImGui::Button("Spawn Slime"))
		{
			spawnSlime({ 18,60 });
		}

		if (ImGui::Button("Reset Camera"))
		{
			gameData.camera.zoom = 40.0f;
			gameData.cameraSpeed = 7.0f;
		}

		if (ImGui::Button("Copy"))
		{
			gameData.copyStructure.copyFromMap(gameData.foregroundMap,
				gameData.selectionStart, gameData.selectionEnd);
		}

		ImGui::InputText("File name", gameData.saveName, sizeof(gameData.saveName));

		if (ImGui::Button("Save to file"))
		{
			std::string path = RESOURCES_PATH "structures/";
			path += gameData.saveName;
			path += ".bin";

			saveBlockDataToFile(gameData.copyStructure.mapData, gameData.copyStructure.w, gameData.copyStructure.h,
				path.c_str());
		}

		if (ImGui::Button("Load from file"))
		{
			std::string path = RESOURCES_PATH "structures/";
			path += gameData.saveName;
			path += ".bin";

			loadBlockDataFromFile(gameData.copyStructure.mapData,
				gameData.copyStructure.w, gameData.copyStructure.h,
				path.c_str());
		}

		ImGui::Separator();


		ImGui::SliderFloat("master volume", &getSettings().masterVolume, 0, 1);
		ImGui::SliderFloat("sound volume", &getSettings().soundsVolume, 0, 1);
		ImGui::SliderFloat("music volume", &getSettings().musicVolume, 0, 1);

		if (ImGui::Button("Save settings"))
		{
			saveSettings();
		}

		if (ImGui::Button("Load settings"))
		{
			loadSettings();

		}

		if (ImGui::Button("Play sound"))
		{
			Audio::playSound(Audio::placeBlock);
		}

		if (ImGui::Button("Play music Forest"))
		{
			Audio::playMusic(Audio::musicForest);
		}

		if (ImGui::Button("Play music desert"))
		{
			Audio::playMusic(Audio::musicDesert);
		}
		
		ImGui::Separator();

		if (ImGui::Button("Save World"))
		{
			saveWorld(maps, gameData.entities, gameData.player);
		}
		if (ImGui::Button("Load World"))
		{
			if (!loadWorld(maps, gameData.entities, gameData.player))
			{
				return false;
			}
		}

		ImGui::Separator();

		for (int i = 0; i < Block::BLOCKS_COUNT; i++)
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