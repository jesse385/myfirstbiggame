#include "gamePlay.h"


//TODO - refactor maps struct - should not be gameData - changed
WorldMaps maps{
    gamePlay.foregroundMap,
    gamePlay.backgroundMap,
    gamePlay.treeMap
};

void GamePlay::spawnSlime(Vector2 position)
{
    Slime slime;
    slime.physics.Teleport(position);
    auto id = entities.idHolder.getEntityIdAndIncrement();
    entities.entities[id] = std::make_unique<Slime>(slime);

}

void GamePlay::spawnDroppedItem(Vector2 position, int type, bool isBlock)
{
    DroppedItem droppedItem;
    droppedItem.teleport(position);
    droppedItem.itemType = type;
    droppedItem.isBlock = isBlock;
    auto id = entities.idHolder.getEntityIdAndIncrement();
    entities.entities[id] = (std::make_unique<DroppedItem>(droppedItem));

}

Rectangle GamePlay::getInventoryRectangle(float w, float h)
{
    Rectangle inventoryRectangle;
    inventoryRectangle.height = h * 0.30;
    inventoryRectangle.width = inventoryRectangle.height * 3;

    inventoryRectangle = placeRectangleTopLeftCorner(inventoryRectangle, w);

    inventoryRectangle.x += w * 0.01;
    inventoryRectangle.y += h * 0.01;
    return inventoryRectangle;

}

bool GamePlay::initGame()
{

    GenerateWorld(worldWidth, worldHeight, 5555);


    camera.target = { 100,100 };	//world-space center of view
    camera.rotation = 0.0f;
    camera.zoom = 40.0f;

    //test player
    player.physics.Teleport({ 20,60 });
    player.physics.transform.w = 0.9f;
    player.physics.transform.h = 1.8f;
    //end test
    spawnSlime({ 18,60 });

    return true;

}

bool GamePlay::updateGame(AssetManager& assetManager)
{
	Audio::update();
	updateSettings();

	float deltaTime = GetFrameTime();
	if (deltaTime < 0.0f) { deltaTime = 0.0f; }
	if (deltaTime > 1.f / 5) { deltaTime = 1 / 5.f; }

	camera.offset = { GetScreenWidth() / 2.0f, GetScreenHeight() / 2.0f };

	ClearBackground(SKYBLUE);

	if (IsKeyPressed(KEY_F10)) { showImgui = !showImgui; }

#pragma region camera movement
	/*
	if (IsKeyDown(KEY_LEFT)) { camera.target.x -= cameraSpeed * deltaTime; }
	if (IsKeyDown(KEY_RIGHT)) { camera.target.x += cameraSpeed * deltaTime; }
	if (IsKeyDown(KEY_UP)) { camera.target.y -= cameraSpeed * deltaTime; }
	if (IsKeyDown(KEY_DOWN)) { camera.target.y += cameraSpeed * deltaTime; }
	*/
	//player
	static float CAMERA_SPEED = 10;
	{
		bool moving = 0;
		bool falling = 0;
		int jump = 30;
		if (IsKeyDown(KEY_A)) { player.physics.transform.pos.x -= CAMERA_SPEED * GetFrameTime(); moving = true; player.animations.movingLeft = true; }
		if (IsKeyDown(KEY_D)) { player.physics.transform.pos.x += CAMERA_SPEED * GetFrameTime(); moving = true; player.animations.movingLeft = false; }
		if (creative)
		{
			if (IsKeyDown(KEY_W)) { player.physics.transform.pos.y -= CAMERA_SPEED * GetFrameTime(); moving = true; }
			if (IsKeyDown(KEY_S)) { player.physics.transform.pos.y += CAMERA_SPEED * GetFrameTime(); moving = true; }

		};
		if (IsKeyPressed(KEY_SPACE)) { player.physics.PlayerJump(12.0f, player.GetPosition().y, player.physics.transform.h, worldHeight); }
		if (player.physics.downTouch)
		{
			falling = 0;
		}
		else
		{
			falling = 1;
		}

		if (falling)
		{
			player.animations.setAnimation(2);
		}
		else if (moving)
		{
			player.animations.setAnimation(1);
		}
		else
		{
			player.animations.setAnimation(0);
		}

		player.animations.update(deltaTime, 0.08, 7);

	}

#pragma endregion

#pragma region entities

	bool insideInventoryMenu = 0;
	Rectangle inventoryRectangle = getInventoryRectangle(GetScreenWidth(), GetScreenHeight());
	if (insideInventory && CheckCollisionPointRec(GetMousePosition(), inventoryRectangle))
	{
		insideInventoryMenu = true;
	}

	//lamba update entity function
	auto updateEntityPhysics = [&](Entity& entity, bool applyGravity = true)
		{
			if (applyGravity) { entity.physics.ApplyGravity(); }
			entity.physics.UpdateForces(deltaTime);
			entity.physics.ResolveConstraints(foregroundMap);
			entity.physics.UpdateFinal();
		};
	//update player physics
	updateEntityPhysics(player, !creative);

	camera.target = player.GetPosition();
	Vector2 playerPos = player.GetPosition();
	//clamp camera
	{
		float zoom = camera.zoom;
		float screenWidth = GetScreenWidth();
		float screenHeight = GetScreenHeight();

		float halfViewWidth = (screenWidth * 0.5f / zoom);
		float halfViewHeight = (screenHeight * 0.5f / zoom);

		float minX = halfViewWidth;
		float maxX = foregroundMap.w - halfViewWidth;
		float minY = halfViewHeight;
		float maxY = foregroundMap.h - halfViewHeight;

		camera.target.x = Clamp(camera.target.x, minX, maxX);
		camera.target.y = Clamp(camera.target.y, minY, maxY);


	}

	//update entities
	std::ranlux24_base rng(std::random_device{}());
	for (auto it = entities.entities.begin(); it != entities.entities.end();)
	{
		EntityUpdateData updateData
		{
			player.GetPosition(),
			rng,
			entities,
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
			it = entities.entities.erase(it);


		}
		else
		{
			updateEntityPhysics(*it->second, true);

			++it;
		}

	}



#pragma endregion

	Vector2 worldPos = GetScreenToWorld2D(GetMousePosition(), camera);
	int blockX = (int)floor(worldPos.x);
	int blockY = (int)floor(worldPos.y);

	if (creativeSelectedBlock < 0) { creativeSelectedBlock = 0; }
	if (creativeSelectedBlock >= Block::BLOCKS_COUNT) { creativeSelectedBlock = Block::BLOCKS_COUNT - 1; }
	if (IsKeyDown(KEY_LEFT_CONTROL) && IsMouseButtonDown(MOUSE_BUTTON_RIGHT)) { creative = true; creativeSelectedBlock = foregroundMap.getBlockSafe(blockX, blockY)->type; }

	if (showImgui)
	{
		if (IsKeyPressed(KEY_ONE)) { selectionStart = Vector2{ (float)blockX,(float)blockY }; }
		if (IsKeyPressed(KEY_TWO)) { selectionEnd = Vector2{ (float)blockX,(float)blockY }; }
		if (IsKeyPressed(KEY_THREE)) { copyStructure.pasteIntoMap(foregroundMap, Vector2{ (float)blockX,(float)blockY }); }

		if (selectionStart.x > selectionEnd.x)
		{
			std::swap(selectionStart.x, selectionEnd.x);
		}
		if (selectionStart.y > selectionEnd.y)
		{
			std::swap(selectionStart.y, selectionEnd.y);
		}

	}

	//Player Mouse input
	const float maxReach = 20.0f;
	float distSq = Vector2DistanceSqr(playerPos, worldPos);
	bool inReach = distSq <= (maxReach * maxReach);
	if (!showImgui)
	{
		bool clickedSlime = false;
		if (!insideInventoryMenu)
			if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT) && inReach)
			{

				for (auto& [id, e] : entities.entities)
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
		if (!insideInventoryMenu)
			if (IsMouseButtonDown(MOUSE_BUTTON_LEFT) && !clickedSlime && inReach)
			{
				auto b = foregroundMap.getBlockSafe(blockX, blockY);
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
				auto b = foregroundMap.getBlockSafe(blockX, blockY);
				if (b)
				{
					b->type = creativeSelectedBlock;
				}
			}

		if (IsKeyPressed(KEY_TAB))
		{
			insideInventory = !insideInventory;
		}
	}

	//background
	{
		int backgroundType = DrawBackground::forest;
		int desiredMusic = Audio::musicForest;
		const Vector2 playerPos = player.GetPosition();
		bool inDesert = playerPos.x > foregroundMap.desertStart &&
			playerPos.x < foregroundMap.desertEnd;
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
		background.setBackground(backgroundType);

		background.draw(deltaTime, assetManager, camera, { (float)foregroundMap.w, (float)foregroundMap.h });

	}
	BeginMode2D(camera);

	//set screen boundaries to cull Draw
	Vector2 topLeft = GetScreenToWorld2D({ 0.0f,0.0f }, camera);
	Vector2 bottomRight = GetScreenToWorld2D({ static_cast<float>(GetScreenWidth()), static_cast<float>(GetScreenHeight()) }, camera);
	int minX = static_cast<int>(std::floor(topLeft.x));
	int maxX = static_cast<int>(std::ceil(bottomRight.x));
	int minY = static_cast<int>(std::floor(topLeft.y));
	int maxY = static_cast<int>(std::ceil(bottomRight.y));
	if (minX < 0) { minX = 0; }
	if (minY < 0) { minY = 0; }
	if (maxX > foregroundMap.w) { maxX = foregroundMap.w; }
	if (maxY > foregroundMap.h) { maxY = foregroundMap.h; }

	//draw background first
	for (int y = minY; y < maxY; y++)
		for (int x = minX; x < maxX; x++)
		{
			auto& b = backgroundMap.getBlocUnsafe(x, y);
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
	for (int y = minY; y < maxY; y++)
		for (int x = minX; x < maxX; x++)
		{
			auto& b = foregroundMap.getBlocUnsafe(x, y);

			if (b.type == Block::air) { continue; }

			float size = 1;			//want to draw blocks at a unit of 1 to simplify math

			Rectangle src = getTextureAtlas(b.type, 0, 32, 32);
			Rectangle dst = { static_cast<float>(x) * size, static_cast<float>(y) * size, size, size };

			if (b.type == Block::woodLog)
			{
				auto* treeTile = treeMap.getBlockSafe(x, y);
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
	if (!insideInventoryMenu && creative && creativeSelectedBlock != Block::air)
	{
		float size = 1.0f;
		Rectangle src = getTextureAtlas(creativeSelectedBlock, 0, 32, 32);
		Rectangle dst = { static_cast<float>(blockX) * size, static_cast<float>(blockY) * size, size, size };

		DrawTexturePro(
			assetManager.textures,
			src,
			dst,
			{ 0,0 },
			0.0f,
			Fade(WHITE, 0.8f)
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
		rect.x = selectionStart.x;
		rect.y = selectionStart.y;
		rect.width = selectionEnd.x - selectionStart.x;
		rect.height = selectionEnd.y - selectionStart.y;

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
	for (auto& e : entities.entities)
	{
		e.second->render(assetManager);
	}

	//test player
	/*
	Transform2D playerSprite = player.physics.transform;
	playerSprite.w = 1;
	playerSprite.h = 2;
	playerSprite.pos.y -= (playerSprite.h - player.physics.transform.h) / 2;
	DrawTexturePro(
		assetManager.player,
		{ 0,0,(float)assetManager.player.width, (float)assetManager.player.height },
		playerSprite.getAABB(), //dest
		{ 0,0 }, //origin (top left corner
		0.0f,
		WHITE //tint
	);
	*/
	player.render(assetManager);
	DrawRectangleLinesEx(player.physics.transform.getAABB(), 0.1, { 20,101,250,120 });

	EndMode2D();
	DrawFPS(10, 10);

#pragma region ui
	//ui- life hearts
	{
		float w = GetScreenWidth();
		float h = GetScreenHeight();

		setPlayerHeartUIAnimation(assetManager, gamePlay);
		if (insideInventory)
		{
			Rectangle inventoryRectangle = getInventoryRectangle(w, h);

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
				for (int j = 0; j < 3; j++)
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
	if (showImgui)
	{
		ImGui::Begin("Camera Controls");
		ImGui::SliderFloat("Zoom", &camera.zoom, 5.0f, 60.0f);
		ImGui::SliderFloat("Move Speed", &CAMERA_SPEED, 7.0f, 100.0f);

		ImGui::Checkbox("Creative", &creative);

		if (ImGui::Button("Hurt Player"))
		{
			player.life -= 1;
		}


		//test if we can hurt slime
		if (ImGui::Button("Hurt a slime"))
		{
			for (auto& e : entities.entities)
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
			camera.zoom = 40.0f;
			cameraSpeed = 7.0f;
		}

		if (ImGui::Button("Copy"))
		{
			copyStructure.copyFromMap(foregroundMap,
				selectionStart, selectionEnd);
		}

		ImGui::InputText("File name", saveName, sizeof(saveName));

		if (ImGui::Button("Save to file"))
		{
			std::string path = RESOURCES_PATH "structures/";
			path += saveName;
			path += ".bin";

			saveBlockDataToFile(copyStructure.mapData, copyStructure.w, copyStructure.h,
				path.c_str());
		}

		if (ImGui::Button("Load from file"))
		{
			std::string path = RESOURCES_PATH "structures/";
			path += saveName;
			path += ".bin";

			loadBlockDataFromFile(copyStructure.mapData,
				copyStructure.w, copyStructure.h,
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
			saveWorld(maps, entities, player);
		}
		if (ImGui::Button("Load World"))
		{
			if (!loadWorld(maps, entities, player))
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
				creativeSelectedBlock = i;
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
