#pragma once
#include <saveMap.h>
#include "structure.h"
#include "physics.h"
#include <entities/slime.h>


struct GameData
{
	GameMap<Block> foregroundMap;
	GameMap<Block> backgroundMap;
	GameMap<Tree> treeMap;
	Camera2D camera;
	float cameraSpeed = 7.0f;

	int creativeSelectedBlock = Block::dirt;


	Vector2 selectionStart = {};
	Vector2 selectionEnd = {};
	Structure copyStructure;

	char saveName[100] = {};

	PhysicalEntity player;
	Slime slime;

};
inline GameData gameData;