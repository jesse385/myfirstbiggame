#include "worldGeneration.h"
#include <FastNoiseSIMD.h>
#include <saveMap.h>
#include "gamePlay.h"


void GenerateWorld(int width, int height, int seed)
{
	gamePlay.foregroundMap.create(width, height);
	gamePlay.backgroundMap.create(width, height);
	gamePlay.treeMap.create(width, height);

	std::ranlux24_base rng(seed);


	//terrain generation

	int dirtType = Block::dirt;
	int backDirtType = Block::dirtBack;
	int grassType = Block::grassBlock;
	int stoneType = Block::stone;
	int backStoneType = Block::stoneBack;

	std::vector<int> stoneHeights;
	int startStoneHeight = 90;
	std::vector<float> caveNoise = GenerateCaveNoise(width, height, seed);
	std::vector<float> dirtNoise = GenerateDirtNoise(width, seed);
	GenerateStone(width, height, rng, startStoneHeight, stoneHeights, stoneType, backStoneType);
	GenerateDirt(width, height, dirtNoise, stoneHeights, dirtType, backDirtType, grassType, stoneType, backStoneType);
	GenerateDesert(width, height, rng, stoneHeights, dirtType, backDirtType, grassType, stoneType, backStoneType);

	GenerateCaves(width, height, caveNoise);
	GeneratePerlinWorms(width, height, rng);
	GenerateOres(width, height, rng, stoneHeights);
	GenerateTrees(width, height, rng);


}

void GenerateTrees(int width, int height, std::ranlux24_base& rng)
{
	for (int y = 1; y < height + 1; y++)
		for (int x = 0; x < width; x++)
		{
			auto* b = gamePlay.foregroundMap.getBlockSafe(x, y);
			if (b && b->type == Block::grassBlock)
			{
				auto* above = gamePlay.foregroundMap.getBlockSafe(x, y - 1);
				if (above && above->type == Block::air)
				{
					if (getRandomFloat(rng, 1, 100) <= 10)
					{
						int treeHeight = GetRandomValue(4, 7);
						for (int h = 0; h < treeHeight; h++)
						{
							int targetY = (y - 1) - h;
							auto* treeBlock = gamePlay.foregroundMap.getBlockSafe(x, targetY);
							auto* treeVariation = gamePlay.treeMap.getBlockSafe(x, targetY);
							if (!treeBlock || !treeVariation)continue;

							treeBlock->type = Block::woodLog;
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
								auto* leafBlock = gamePlay.foregroundMap.getBlockSafe(leafX, leafY);
								if (leafBlock && leafBlock->type == Block::air)
								{
									leafBlock->type = Block::leaves;
								}
							}
						}
					}
				}
			}
		}

}

void GenerateStone(int width, int height,std::ranlux24_base& rng, int startStoneHeight, std::vector<int>& stoneHeights, int stoneType, int backStoneType)
{
	stoneHeights.assign(width, startStoneHeight);
	int stoneHeight = startStoneHeight;
	int keepDirectionTimeStone = getRandomInt(rng, 5, 40);
	int directionStone = getRandomInt(rng, -2, 2);


	for (int x = 0; x < width; x++)
	{

		keepDirectionTimeStone--;
		if (keepDirectionTimeStone <= 0)
		{
			keepDirectionTimeStone = getRandomInt(rng, 5, 40);
			directionStone = getRandomInt(rng, -2, 2);
		}
		else if (directionStone == -1)
		{
			if (getRandomChance(rng, 0.25)) stoneHeight--;
			
		}
		else if (directionStone == -2)
		{
			if (getRandomChance(rng, 0.25)) stoneHeight--;
			if (getRandomChance(rng, 0.25)) stoneHeight--;
		}
		else if (directionStone == 1)
		{
			if (getRandomChance(rng, 0.25)) stoneHeight++;
			
		}
		else if (directionStone == 2)
		{
			if (getRandomChance(rng, 0.25)) stoneHeight++;
			if (getRandomChance(rng, 0.25)) stoneHeight++;
			
		}

		//const int minStoneY = std::max(60, dirtHeight + 12);
		if (stoneHeight < 80) stoneHeight = 80;
		if (stoneHeight > 160) stoneHeight = 160;
		stoneHeights[x] = stoneHeight;

		for (int y = 0; y < height; y++)
		{

			auto& block = gamePlay.foregroundMap.getBlocUnsafe(x, y);
			auto& wall = gamePlay.backgroundMap.getBlocUnsafe(x, y);
			if (y >= stoneHeight)
			{
				block.type = stoneType;
				wall.type = backStoneType;
				wall.Col = wall.type;
				wall.Row = GetRandomValue(0, 3);
			}

		}


	}

}

void GenerateDirt(int width, int height, std::vector<float> noise, const std::vector<int>& stoneHeights, int dirtType, int backDirtType, int grassType, int stoneType, int backStoneType)
{
	for (int x = 0; x < width; x++)
	{
		//Noise
		int stoneY = stoneHeights[x];
		float dirtThickness = 35.0f * noise[x]; //replace with noise later
		int surfaceY = stoneY - dirtThickness; 

		for (int y = 0; y < height; y++)
		{

			auto& block = gamePlay.foregroundMap.getBlocUnsafe(x, y);
			auto& wall = gamePlay.backgroundMap.getBlocUnsafe(x, y);
			
			if (y < surfaceY)
			{
				block.type = Block::air;
				wall.type = Block::air;
			}

			if (y == surfaceY)
			{
				if (stoneY <= surfaceY)
				{

					block.type = stoneType;
					wall.type = backStoneType;
					wall.Col = wall.type;
					wall.Row = GetRandomValue(0, 3);
				}
				else
				{
					block.type = grassType;
					wall.type = backDirtType;
					wall.Col = wall.type;
					wall.Row = GetRandomValue(0, 3);
				}
			}
			else if (y > surfaceY && block.type != Block::stone)
			{
				block.type = dirtType;
				wall.type = backDirtType;
				wall.Col = wall.type;
				wall.Row = GetRandomValue(0, 3);

			}

			
		

			
		}
	}

}

std::vector<float> GenerateDirtNoise(int width, int seed)
{
	std::unique_ptr<FastNoiseSIMD> dirtNoiseGenerator(FastNoiseSIMD::NewFastNoiseSIMD());
	dirtNoiseGenerator->SetSeed(seed);
	dirtNoiseGenerator->SetNoiseType(FastNoiseSIMD::NoiseType::SimplexFractal);
	dirtNoiseGenerator->SetFractalOctaves(1);
	dirtNoiseGenerator->SetFractalGain(0.4f);
	dirtNoiseGenerator->SetFrequency(0.02);

	float* dirtNoise = FastNoiseSIMD::GetEmptySet(width);
	dirtNoiseGenerator->FillNoiseSet(dirtNoise, 0, 0, 0, width, 1, 1);

	//convert from [-1,1] to [0,1]
	std::vector<float> outDirtNoise(width);
	for (int i = 0; i < width; i++)
	{
		outDirtNoise[i] = (dirtNoise[i] + 1) / 2;

	}

	FastNoiseSIMD::FreeNoiseSet(dirtNoise);
	return outDirtNoise;
}

void FillDirtNoise(int width, int seed, std::vector<float>& outDirtNoise)
{
	outDirtNoise.resize(width);
}

std::vector<float> GenerateCaveNoise(int width, int height, int seed)
{
	std::unique_ptr<FastNoiseSIMD> cavesNoiseGenerator(FastNoiseSIMD::NewFastNoiseSIMD());
	cavesNoiseGenerator->SetSeed(seed);
	cavesNoiseGenerator->SetNoiseType(FastNoiseSIMD::NoiseType::SimplexFractal);
	cavesNoiseGenerator->SetFractalOctaves(3);
	cavesNoiseGenerator->SetFrequency(0.02f);

	int totalCount = width * height;
	float* cavesNoise = FastNoiseSIMD::GetEmptySet(totalCount);
	cavesNoiseGenerator->FillNoiseSet(cavesNoise, 0, 0, 0, height, width, 1);

	std::vector<float> outCaveNoise(totalCount);
	for (int i = 0; i < totalCount; i++)
	{
		outCaveNoise[i] = (cavesNoise[i] + 1) / 2;
	}

	FastNoiseSIMD::FreeNoiseSet(cavesNoise);
	return outCaveNoise;
}

void FillCaveNoise(int width, int height, int seed, std::vector<float>& cavesNoise)
{
	cavesNoise.resize(width * height);

}

void GenerateCaves(int width, int height, const std::vector<float>& caveNoise, float threshold)
{

	for (int x = 0; x < width; x++)
	{
		for (int y = 0; y < height; y++)
		{
			if (caveNoise[x + y * width] < threshold)
			{
				auto& block = gamePlay.foregroundMap.getBlocUnsafe(x, y);
				block.type = Block::air;
			}

		}
	}



}

void GeneratePerlinWorms(int width, int height, std::ranlux24_base& rng)
{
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

						auto block = gamePlay.foregroundMap.getBlockSafe(digX, digY);
						if (block)
						{
							block->type = Block::air;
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

}

void GenerateDesert(int width, int height, std::ranlux24_base rng, std::vector<int> stoneHeights, int dirtType, int backDirtType, int grassType, int stoneType, int backStoneType)
{
	dirtType = Block::sand;
	backDirtType = Block::sandBack;
	grassType = Block::sand;
	stoneType = Block::sandStone;
	backStoneType = Block::sandStoneBack;
	
	int desertStart = getRandomInt(rng, 10, width - 210);
	int desertEnd = desertStart + 100 + getRandomInt(rng, 0, 100);
	if (desertEnd > width) { desertEnd = width; }

	//biome transition for background parallax----
	gamePlay.foregroundMap.desertStart = desertStart;
	gamePlay.foregroundMap.desertEnd = desertEnd;
	//----------------------------------------------
	for (int x = desertStart; x < desertEnd; x++)
	{
		
		bool inDesert = (x >= desertStart && x <= desertEnd);

		if (inDesert)
		{
			
			int desertMid = (desertStart + desertEnd) / 2;
			int desertHalfWidth = (desertEnd - desertStart) / 2;
			int distanceFromDesertMid = std::abs(x - desertMid);

			
			float desertDistance = 1 - distanceFromDesertMid / float(desertHalfWidth);
			int baseStoneY = stoneHeights[x];
			int desertStoneStart = 10 + baseStoneY;
			int desertStoneDepth = 20 + baseStoneY;
			int triangleStoneY = desertStoneStart + desertDistance * desertStoneDepth;

			bool foundSurface = false;
			for (int y = 0; y < height; y++)
			{
				auto& block = gamePlay.foregroundMap.getBlocUnsafe(x, y);
				auto& wall = gamePlay.backgroundMap.getBlocUnsafe(x, y);


				if (block.type == Block::air && wall.type == Block::air) continue;
				//apply stone if below 
				if (y > triangleStoneY)
				{
					block.type = Block::stone;
					wall.type = Block::stoneBack;
					wall.Col = wall.type;
					wall.Row = GetRandomValue(0, 3);
				}
				else if (!foundSurface && block.type != Block::air)
				{
					block.type = grassType;
					wall.type = backDirtType;
					foundSurface = true;
				}
				else
				{
					block.type = dirtType;
					wall.type = backDirtType;
				}

				wall.Col = wall.type;
				wall.Row = GetRandomValue(0, 3);
			}
		}

	}



}

void GenerateOres(int width, int height, std::ranlux24_base rng, std::vector<int> stoneHeights)
{

	//Generate Iron
	
	for (int x = 1; x < width - 1; x++)
	{

		const int offSet[4][2] = { { 0,1 },{ 0,-1 },{ 1,0 },{ -1,0 } };
		int ironStart = stoneHeights[x] + 15;
		int ironEnd = ironStart + 75;
		for (int y = 1; y < height - 1; y++)
		{
			auto& seedBlock = gamePlay.foregroundMap.getBlocUnsafe(x, y);
			if (y > ironStart && y < ironEnd && seedBlock.type == Block::stone)
			{
				int ironSpawn = getRandomInt(rng, 1, 100);
				int threshold = 2;
				if (ironSpawn < threshold)
				{
					seedBlock.type = Block::iron;
				

					for (const auto& off : offSet)
					{
						if (getRandomInt(rng, 1, 100) < 50)
						{
							auto* neighbor = gamePlay.foregroundMap.getBlockSafe(x + off[0], y + off[1]);
							if (neighbor && neighbor->type == Block::stone)
							{
								neighbor->type = Block::iron;

								for(const auto& off :offSet)
									if (getRandomInt(rng, 1, 100) < 25)
									{
										auto* bigBong = gamePlay.foregroundMap.getBlockSafe(x + off[0], y + off[1]);
										if (bigBong && bigBong->type == Block::stone)
										{
											bigBong->type = Block::iron;
										}
									}
							}
						}
					}
				}
			

				
			}


		}

	}


	//generate copper
	for (int x = 1; x < width - 1; x++)
	{

		const int offSetC[4][2] = { { 0,1 },{ 0,-1 },{ 1,0 },{ -1,0 } };
		int copperStart = stoneHeights[x];
		int copperEnd = copperStart + 63;
		for (int y = 1; y < height - 1; y++)
		{
			auto& seedBlock = gamePlay.foregroundMap.getBlocUnsafe(x, y);
			if (y > copperStart && y < copperEnd && seedBlock.type == Block::stone)
			{
				int copperSpawn = getRandomInt(rng, 1, 100);
				int thresholdCop = 3;
				if (copperSpawn < thresholdCop)
				{
					seedBlock.type = Block::copper;


					for (const auto& off : offSetC)
					{
						if (getRandomInt(rng, 1, 100) < 42)
						{
							auto* neighbor = gamePlay.foregroundMap.getBlockSafe(x + off[0], y + off[1]);
							if (neighbor && neighbor->type == Block::stone)
							{
								neighbor->type = Block::copper;

								for (const auto& off : offSetC)
									if (getRandomInt(rng, 1, 100) < 33)
									{
										auto* bigBong = gamePlay.foregroundMap.getBlockSafe(x + off[0], y + off[1]);
										if (bigBong && bigBong->type == Block::stone)
										{
											bigBong->type = Block::copper;
										}
									}
							}
						}
					}
				}



			}


		}

	}

	//generate gold
	for (int x = 1; x < width - 1; x++)
	{

		const int offSetG[4][2] = { { 0,1 },{ 0,-1 },{ 1,0 },{ -1,0 } };
		int goldStart = stoneHeights[x] + 50;
		int goldEnd = goldStart + 65;
		for (int y = 1; y < height - 1; y++)
		{
			auto& seedBlock = gamePlay.foregroundMap.getBlocUnsafe(x, y);
			if (y > goldStart && y < goldEnd && seedBlock.type == Block::stone)
			{
				int copperSpawn = getRandomInt(rng, 1, 100);
				int thresholdCop = 2;
				if (copperSpawn < thresholdCop)
				{
					seedBlock.type = Block::gold;


					for (const auto& off : offSetG)
					{
						if (getRandomInt(rng, 1, 100) < 19)
						{
							auto* neighbor = gamePlay.foregroundMap.getBlockSafe(x + off[0], y + off[1]);
							if (neighbor && neighbor->type == Block::stone)
							{
								neighbor->type = Block::gold;

								for (const auto& off : offSetG)
									if (getRandomInt(rng, 1, 100) < 55)
									{
										auto* bigBong = gamePlay.foregroundMap.getBlockSafe(x + off[0], y + off[1]);
										if (bigBong && bigBong->type == Block::stone)
										{
											bigBong->type = Block::gold;
										}
									}
							}
						}
					}
				}



			}


		}

	}

	//generate ruby
	for (int x = 1; x < width - 1; x++)
	{

		const int offSetE[4][2] = { { 0,1 },{ 0,-1 },{ 1,0 },{ -1,0 } };
		int emStart = stoneHeights[x] + 100;
		int emEnd = emStart + 65;
		for (int y = 1; y < height - 1; y++)
		{
			auto& seedBlock = gamePlay.foregroundMap.getBlocUnsafe(x, y);
			if (y > emStart && y < emEnd && seedBlock.type == Block::stone)
			{
				int copperSpawn = getRandomInt(rng, 1, 100);
				int thresholdCop = 2;
				if (copperSpawn < thresholdCop)
				{
					seedBlock.type = Block::rubyBlock;


					for (const auto& off : offSetE)
					{
						if (getRandomInt(rng, 1, 100) < 15)
						{
							auto* neighbor = gamePlay.foregroundMap.getBlockSafe(x + off[0], y + off[1]);
							if (neighbor && neighbor->type == Block::stone)
							{
								neighbor->type = Block::rubyBlock;

								for (const auto& off : offSetE)
									if (getRandomInt(rng, 1, 100) < 63)
									{
										auto* bigBong = gamePlay.foregroundMap.getBlockSafe(x + off[0], y + off[1]);
										if (bigBong && bigBong->type == Block::stone)
										{
											bigBong->type = Block::rubyBlock;
										}
									}
							}
						}
					}
				}



			}


		}

	}
}

