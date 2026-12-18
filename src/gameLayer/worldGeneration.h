#pragma once
#include "gameMap.h"
#include <raylib.h>
#include "randomStuff.h"
#include "gameData.h"




void GenerateWorld(int width, int height, int seed);
void GenerateTrees(int width, int height, std::ranlux24_base& rng);
void GenerateStone(int width, int height, std::ranlux24_base& rng, int startStoneHeight, std::vector<int>& stoneHeights, int stoneType, int backStoneType);
void GenerateDirt(int width, int height, std::vector<float> noise, const std::vector<int>& stoneHeights, int dirtType, int backDirtType, int grassType, int stoneType, int backStoneType);
std::vector<float> GenerateDirtNoise(int width, int seed);
void FillDirtNoise(int width, int seed, std::vector<float>& outDirtNoise);
std::vector<float> GenerateCaveNoise(int width,int height, int seed);
void FillCaveNoise(int width, int height, int seed, std::vector<float>& cavesNoise);

void GenerateCaves(int width, int height, const std::vector<float>& caveNoise, float threshold = 0.33f);
void GeneratePerlinWorms(int width, int height, std::ranlux24_base& rng);
void GenerateDesert(int width, int height, std::ranlux24_base rng, std::vector<int> stoneHeights, int dirtType, int backDirtType, int grassType, int stoneType, int backStoneType);

void GenerateOres(int width, int height, std::ranlux24_base rng, std::vector<int> stoneHeights);


