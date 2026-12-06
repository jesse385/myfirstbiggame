#pragma once
#include "gameMap.h"
#include <raylib.h>
#include "randomStuff.h"


struct GameData
{
	GameMap<ForegroundBlock> foregroundMap;
	GameMap<BackgroundBlock> backgroundMap;
	GameMap<Tree> treeMap;
	Camera2D camera;
	float cameraSpeed = 7.0f;

	int creativeSelectedBlock = ForegroundBlock::dirt;

};

inline GameData gameData;


void GenerateWorld(int width, int height, int seed);

