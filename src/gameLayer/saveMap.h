#pragma once
#include <vector>
#include <blocks.h>
#include <fstream>
#include <nlohmann/json.hpp>
#include "gameData.h"


bool saveBlockDataToFile(std::vector<Block> blocks, int w, int h, const char* fileName);
bool saveTreeDataToFile(std::vector<Tree> blocks, int w, int h, const char* fileName);

bool loadBlockDataFromFile(std::vector<Block>& blocks, int& w, int& h, const char* fileName);
bool loadTreeDataFromFile(std::vector<Tree>& blocks, int& w, int& h, const char* fileName);


template <typename T>
struct GameMap;
struct Tree;
struct Player;
struct EntityHolder;

struct WorldMaps {
	GameMap<Block>& foregroundMap;
	GameMap<Block>& backgroundMap;
	GameMap<Tree>& treeMap;

};

//bool saveBlockDataToFile(const std::vector<Block>& blocks, int w, int h, const char* fileName);
//bool loadBlockDataFromFile(const std::vector<Block>& blocks, int& w, int& h, const char* fileName);

void saveWorld(WorldMaps& maps, EntityHolder& entities, Player& player);

bool loadWorld(WorldMaps& maps, EntityHolder& entities, Player& player);

void saveWorldOnly(WorldMaps& maps);

void saveEntitiesOnly(EntityHolder& entities, Player& player);