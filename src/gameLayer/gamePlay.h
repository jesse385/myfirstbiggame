#pragma once
#include <entityIdHolder.h>
#include "player.h"
#include "entities/items.h"
#include <audio.h>
#include <settings.h>
#include <drawBackground.h>
#include <ui.h>
#include "blocks.h"
#include <saveMap.h>
#include "assetManager.h"
#include <raylib.h>
#include <imgui.h>
#include <rlImGui.h>
#include "worldGeneration.h"
#include "helpers.h"


struct GamePlay
{
	GameMap<Block> foregroundMap;
	GameMap<Block> backgroundMap;
	GameMap<Tree> treeMap;
	Camera2D camera;
	float cameraSpeed = 7.0f;

	DrawBackground background;

	int creativeSelectedBlock = Block::dirt;


	Vector2 selectionStart = {};
	Vector2 selectionEnd = {};
	Structure copyStructure;

	char saveName[100] = {};

	Player player;
	EntityHolder entities;

	bool insideInventory = false;

	bool showImgui = false;
	bool creative = false;
	bool playerTest = false;
	bool entitySurvival = true;
	int currentMusic = -1;

	int worldWidth = 800;
	int worldHeight = 300;



	void spawnSlime(Vector2 position);
	void spawnDroppedItem(Vector2 position, int type, bool isBlock = true);
	Rectangle getInventoryRectangle(float w, float h);
	
	bool initGame();
	bool updateGame(AssetManager& assetManager);



};
inline GamePlay gamePlay;