#include "worldGeneration.h"
#include <FastNoiseSIMD.h>


void GenerateWorld(int width, int height, int seed) 
{
	gameData.foregroundMap.create(width, height);
	gameData.backgroundMap.create(width, height);
	gameData.treeMap.create(width, height);

	std::ranlux24_base rng(seed);


	//terrain generation
#pragma region Terrain Generation

	int desertStart = getRandomInt(rng, 10, width - 210);
	int desertEnd = desertStart + 100 + getRandomInt(rng, 0, 100);
	if (desertEnd > width) { desertEnd = width; }
	


	std::unique_ptr<FastNoiseSIMD> dirtNoiseGenerator(FastNoiseSIMD::NewFastNoiseSIMD());
	std::unique_ptr<FastNoiseSIMD> cavesNoiseGenerator(FastNoiseSIMD::NewFastNoiseSIMD());


	dirtNoiseGenerator->SetSeed(seed);
	cavesNoiseGenerator->SetSeed(seed);

	dirtNoiseGenerator->SetNoiseType(FastNoiseSIMD::NoiseType::SimplexFractal);
	dirtNoiseGenerator->SetFractalOctaves(1);
	dirtNoiseGenerator->SetFractalGain(0.4f);
	dirtNoiseGenerator->SetFrequency(0.02);

	cavesNoiseGenerator->SetNoiseType(FastNoiseSIMD::NoiseType::SimplexFractal);
	cavesNoiseGenerator->SetFractalOctaves(3);
	cavesNoiseGenerator->SetFrequency(0.02f);

	float* dirtNoise = FastNoiseSIMD::GetEmptySet(width);

	dirtNoiseGenerator->FillNoiseSet(dirtNoise, 0, 0, 0, width, 1, 1);

	//convert from [-1,1] to [0,1]
	for (int i = 0; i < width; i++)
	{
		dirtNoise[i] = (dirtNoise[i] + 1) / 2;

		//stoneNoise[i] = std::pow(stoneNoise[i],2); //steeper mountains
	}

	float* cavesNoise = FastNoiseSIMD::GetEmptySet(width * height);
	cavesNoiseGenerator->FillNoiseSet(cavesNoise, 0, 0, 0, height, width, 1);

	for (int i = 0; i < width * height; i++)
	{
		cavesNoise[i] = (cavesNoise[i] + 1) / 2;

	}
	auto getCaveNoise = [&](int x, int y)
		{
			return cavesNoise[x + y * width];
		};


	int dirtOffsetStart = -5;
	int dirtOffsetEnd = 35;

	int stoneHeight = 90;

	int keepDirectionTimeStone = getRandomInt(rng, 5, 40);
	int directionStone = getRandomInt(rng, -2, 2);


	for (int x = 0; x < width; x++)
	{
		
		bool inDesert = (x >= desertStart && x <= desertEnd);
		
		//stone code X coordinate
		keepDirectionTimeStone--;
		if (keepDirectionTimeStone <= 0)
		{
			keepDirectionTimeStone = getRandomInt(rng, 5, 40);
			directionStone = getRandomInt(rng, -2, 2);
		}
		else if (directionStone == -1)
		{
			if (getRandomChance(rng, 0.25))
			{
				stoneHeight--;
			}
		}
		else if (directionStone == -2)
		{
			if (getRandomChance(rng, 0.25))
			{
				stoneHeight--;
			}
			if (getRandomChance(rng, 0.25))
			{
				stoneHeight--;
			}
		}
		else if (directionStone == 1)
		{
			if (getRandomChance(rng, 0.25))
			{
				stoneHeight++;
			}
		}
		else if (directionStone == 2)
		{
			if (getRandomChance(rng, 0.25))
			{
				stoneHeight++;
			}
			if (getRandomChance(rng, 0.25))
			{
				stoneHeight++;
			}
		}

		//const int minStoneY = std::max(60, dirtHeight + 12);
		if (stoneHeight < 80)
		{
			stoneHeight = 80;
		}
		if (stoneHeight > 160)
		{
			stoneHeight = 160;
		}
		
		int dirtHeight = dirtOffsetStart + (dirtOffsetEnd - dirtOffsetStart) * dirtNoise[x];
		dirtHeight = stoneHeight - dirtHeight;

		int dirtType = ForegroundBlock::dirt;
		int backDirtType = BackgroundBlock::dirt;
		int grassType = ForegroundBlock::grassBlock;
		int stoneType = ForegroundBlock::stone;
		int backStoneType = BackgroundBlock::stone;

		if (inDesert)
		{
			dirtType = ForegroundBlock::sand;
			grassType = ForegroundBlock::sand;
			stoneType = ForegroundBlock::sandStone;
			backDirtType = BackgroundBlock::sand;
			backStoneType = BackgroundBlock::sandStone;

		}
		

		for (int y = 0; y < height; y++)
		{

			auto& block = gameData.foregroundMap.getBlocUnsafe(x, y);
			auto& wall = gameData.backgroundMap.getBlocUnsafe(x, y);
			if (y < dirtHeight)
			{
				block.type = ForegroundBlock::air;
				wall.backgroundType = BackgroundBlock::air;
			}
			else if (y == dirtHeight)
			{
				if (stoneHeight <= dirtHeight)
				{

					block.type = stoneType;
					wall.backgroundType = backStoneType;
					wall.backCol = wall.backgroundType;
					wall.backRow = GetRandomValue(0, 3);
				}
				else
				{
					block.type = grassType;
					wall.backgroundType = backDirtType;
					wall.backCol = wall.backgroundType;
					wall.backRow = GetRandomValue(0, 3);
				}
			}
			else if (y > stoneHeight)
			{
				block.type = stoneType;
				wall.backgroundType = backStoneType;
				wall.backCol = wall.backgroundType;
				wall.backRow = GetRandomValue(0, 3);
			}
			else
			{
				block.type = dirtType;
				wall.backgroundType = backDirtType;
				wall.backCol = wall.backgroundType;
				wall.backRow = GetRandomValue(0, 3);
			}
			if (inDesert)
			{
				int desertMid = (desertStart + desertEnd) / 2;
				int desertHalfWidth = (desertEnd - desertStart) / 2;
				int distanceFromDesertMid = std::abs(x - desertMid);

				//this gives a value from 0 at edge to 1 at center
				float desertDistance = 1 - distanceFromDesertMid / float(desertHalfWidth);

				int desertStoneStart = 10 + stoneHeight;
				int desertStoneDepth = 20 + stoneHeight;

				int triangleStoneY = desertStoneStart + desertDistance * desertStoneDepth;

				//apply stone if below 
				if (y > triangleStoneY)
				{
					block.type = ForegroundBlock::stone;
					wall.backgroundType = BackgroundBlock::stone;
					wall.backCol = wall.backgroundType;
					wall.backRow = GetRandomValue(0, 3);
				}

			}

			if (getCaveNoise(x, y) < 0.30)
			{
				block.type = ForegroundBlock::air;
			}
		}

	}
	FastNoiseSIMD::FreeNoiseSet(dirtNoise);
	FastNoiseSIMD::FreeNoiseSet(cavesNoise);
	
#pragma region perlin worms
	for (int i = 0; i < 20; i++)
	{
		float x = getRandomInt(rng, 10, width - 10);
		float y = getRandomInt(rng, 51, height - 10);

		float dirX = (getRandomFloat(rng, -1, 1));
		float dirY = (getRandomFloat(rng, -1, 1));

		int wormLength = getRandomInt(rng, 200, 700);
		float radius = 2.5f;

		int changeDirectionTime = getRandomInt(rng, 5, 20);
		for (int j = 0; j < wormLength; j++)
		{
			int intRadius = std::ceil(radius);
			for (int ox = -intRadius; ox <= intRadius; ox++)
			{
				for (int oy = -intRadius; oy <= intRadius; oy++)
				{
					float distSq = ox * ox + oy * oy;
					if (distSq <= radius * radius)
					{
						int digX = x + ox;
						int digY = y + oy;

						auto block = gameData.foregroundMap.getBlockSafe(digX, digY);
						if (block)
						{
							block->type = ForegroundBlock::air;
						}
					}

				}
			}
			changeDirectionTime--;
			if (changeDirectionTime <= 0)
			{
				changeDirectionTime = getRandomInt(rng, 5, 20);
				if (getRandomChance(rng, 0.7))
				{
					float keepFactor = 0.8;
					dirX = dirX * keepFactor + (getRandomFloat(rng, -1, 1)) * (1.f - keepFactor);
					dirY = dirY * keepFactor + (getRandomFloat(rng, -1, 1)) * (1.f - keepFactor);
				}
				else
				{
					float keepFactor = 0.2;
					dirX = dirX * keepFactor + (getRandomFloat(rng, -1, 1)) * (1.f - keepFactor);
					dirY = dirY * keepFactor + (getRandomFloat(rng, -1, 1)) * (1.f - keepFactor);

				}
			}
			//move forward
			x += dirX * 1.5f;
			y += dirY * 1.5f;

			//random radius wobble
			radius += (getRandomFloat(rng, -0.2, 0.2));
			radius = std::clamp(radius, 2.2f, 8.5f);

		}


	}

#pragma endregion


#pragma region Tree generation

	for (int y = 1; y < height + 1; y++)
		for (int x = 0; x < width; x++)
		{
			auto* b = gameData.foregroundMap.getBlockSafe(x, y);
			if (b && b->type == ForegroundBlock::grassBlock)
			{
				auto* above = gameData.foregroundMap.getBlockSafe(x, y - 1);
				if (above && above->type == ForegroundBlock::air)
				{
					if (GetRandomValue(1, 100) <= 10)
					{
						int treeHeight = GetRandomValue(4, 7);
						for (int h = 0; h < treeHeight; h++)
						{
							int targetY = (y - 1) - h;
							auto* treeBlock = gameData.foregroundMap.getBlockSafe(x, targetY);
							auto* treeVariation = gameData.treeMap.getBlockSafe(x, targetY);
							if (!treeBlock || !treeVariation)continue;

							treeBlock->type = ForegroundBlock::woodLog;
							std::uint8_t row = static_cast<std::uint8_t>(GetRandomValue(0, 3));
							if (h == 0) { treeVariation->treeCol = Tree::trunk; treeVariation->treeRow = row; }
							else if (h > 0 && h < treeHeight - 2) { treeVariation->treeCol = Tree::log; treeVariation->treeRow = row; }
							else if (h == treeHeight - 1) { treeVariation->treeCol = Tree::logLeaves; treeVariation->treeRow = row; }

						}
						//leaves
						int topY = (y)-(treeHeight);
						for (int leafOffsetX = -1; leafOffsetX <= 1; leafOffsetX++)
						{
							for (int leafOffsetY = -3; leafOffsetY <= 0; leafOffsetY++)
							{
								if (leafOffsetX == 0 && leafOffsetY == 0)continue;
								if (leafOffsetY == -3 && (leafOffsetX == -1 || leafOffsetX == 1))continue;
								int leafX = x + leafOffsetX;
								int leafY = topY + leafOffsetY;
								auto* leafBlock = gameData.foregroundMap.getBlockSafe(leafX, leafY);
								if (leafBlock && leafBlock->type == ForegroundBlock::air)
								{
									leafBlock->type = ForegroundBlock::leaves;
								}
							}
						}
					}
				}
			}
		}

#pragma endregion
	/* old code
	int keepDirectionTimeDirt = getRandomInt(rng, 5, 40);
	int directionDirt = getRandomInt(rng, -2, 2);

	int keepDirectionTimeStone = getRandomInt(rng, 5, 40);
	int directionStone = getRandomInt(rng, -2, 2);

	int dirtHeight = 70;
	int stoneHeight = 90;

	for (int x = 0; x < width; x++)
	{

		keepDirectionTimeDirt--;
		if (keepDirectionTimeDirt <= 0)
		{
			keepDirectionTimeDirt = getRandomInt(rng, 5, 40);
			directionDirt = getRandomInt(rng, -2, 2);
		}
		else if (directionDirt == -1)
		{
			if (getRandomChance(rng, 0.25))
			{
				dirtHeight--;
			}
		}
		else if (directionDirt == -2)
		{
			if (getRandomChance(rng, 0.25))
			{
				dirtHeight--;
			}
			if (getRandomChance(rng, 0.25))
			{
				dirtHeight--;
			}
		}
		else if (directionDirt == 1)
		{
			if (getRandomChance(rng, 0.25))
			{
				dirtHeight++;
			}
		}
		else if (directionDirt == 2)
		{
			if (getRandomChance(rng, 0.25))
			{
				dirtHeight++;
			}
			if (getRandomChance(rng, 0.25))
			{
				dirtHeight++;
			}
		}
		if (dirtHeight < 50)
		{
			dirtHeight = 50;
		}
		if (dirtHeight > 90)
		{
			dirtHeight = 90;
		}
		//stone code X coordinate
		keepDirectionTimeStone--;
		if (keepDirectionTimeStone <= 0)
		{
			keepDirectionTimeStone = getRandomInt(rng, 5, 40);
			directionStone = getRandomInt(rng, -2, 2);
		}
		else if (directionStone == -1)
		{
			if (getRandomChance(rng, 0.25))
			{
				stoneHeight--;
			}
		}
		else if (directionStone == -2)
		{
			if (getRandomChance(rng, 0.25))
			{
				stoneHeight--;
			}
			if (getRandomChance(rng, 0.25))
			{
				stoneHeight--;
			}
		}
		else if (directionStone == 1)
		{
			if (getRandomChance(rng, 0.25))
			{
				stoneHeight++;
			}
		}
		else if (directionStone == 2)
		{
			if (getRandomChance(rng, 0.25))
			{
				stoneHeight++;
			}
			if (getRandomChance(rng, 0.25))
			{
				stoneHeight++;
			}
		}
		
		//const int minStoneY = std::max(60, dirtHeight + 12);
		if (stoneHeight < 80)
		{
			stoneHeight = 80;
		}
		if (stoneHeight > 160)
		{
			stoneHeight = 160;
		}

		const int surfaceY = std::min(dirtHeight, stoneHeight);
		//height code for block assignment
		for (int y = 0; y < height; y++)
		{
			auto& block = gameData.foregroundMap.getBlocUnsafe(x, y);
			auto& wall = gameData.backgroundMap.getBlocUnsafe(x, y);
			if (y < surfaceY)
			{
				block.type = ForegroundBlock::air;
				wall.backgroundType = BackgroundBlock::air;
			}
			else if (y == surfaceY)
			{
				if (stoneHeight <= dirtHeight)
				{

					block.type = ForegroundBlock::stone;
					wall.backgroundType = BackgroundBlock::stone;
					wall.backCol = wall.backgroundType;
					wall.backRow = GetRandomValue(0, 3);
				}
				else
				{
					block.type = ForegroundBlock::grassBlock;
					wall.backgroundType = BackgroundBlock::dirt;
					wall.backCol = wall.backgroundType;
					wall.backRow = GetRandomValue(0, 3);
				}
			}
			else if (y > stoneHeight)
			{
				block.type = ForegroundBlock::stone;
				wall.backgroundType = BackgroundBlock::stone;
				wall.backCol = wall.backgroundType;
				wall.backRow = GetRandomValue(0, 3);
			}
			else 
			{
				block.type = ForegroundBlock::dirt;
				wall.backgroundType = BackgroundBlock::dirt;
				wall.backCol = wall.backgroundType;
				wall.backRow = GetRandomValue(0, 3);
			}
			
		}
	}
#pragma endregion

*/
}