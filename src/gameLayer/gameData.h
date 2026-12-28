#pragma once
#include <saveMap.h>
#include "structure.h"
#include "physics.h"
#include <entities/slime.h>
#include "entityIdHolder.h"
#include "player.h"
#include <drawBackground.h>

/*
struct GameData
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

};
inline GameData gameData;

*/