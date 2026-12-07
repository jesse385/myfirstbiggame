#pragma once
#include <cstdint>

struct Block
{

	enum
	{
		air = 0,
		dirt,
		grassBlock,
		stone,
		grass,
		sand,
		sandRuby,
		sandStone,
		woodPlank,
		stoneBricks,
		clay,
		woodLog,
		leaves,
		copper,
		iron,
		gold,
		copperBlock,
		ironBlock,
		goldBlock,
		bricks,
		snow,
		ice,
		rubyBlock,
		platform,
		workBench,
		glass,
		furnace,
		painting,
		sappling,
		snowBlueRuby,
		blueRubyBlock,
		door,
		jar,
		table,
		wordrobe,
		bookShelf,
		snowBricks,
		iceTable,
		iceWordrobe,
		iceBookShelf,
		icePlatform,
		sandTable,
		sandWordrobe,
		sandBookShelf,
		sandPlatform,
		woodenChest,
		iceChest,
		sandChest,
		boneChest,
		boneBricks,
		boneBench,
		boneWordrobe,
		boneBookShelf,
		bonePlatform,
		dirtBack,
		stoneBack,
		woodPlankBack,
		sandBack,
		bricksBack,
		glassBack,
		copperBricksBack,
		ironBricksBack,
		goldBricksBack,
		snowBack,
		sandStoneBack,
		boneBricksBack,
		rubyBlockBack,
		glyphsBack,
		blueRubyBlockBack,
		iceBlockBack,
		boneBlockBack,

		BLOCKS_COUNT,


	};

	std::uint16_t type = 0;
	std::uint8_t Col = 0;
	std::uint8_t Row = 0;

	void sanitize()
	{
		if (type >= BLOCKS_COUNT)
		{
			type = 0;
		}
	}
};


struct Tree
{
	enum
	{
		log = 0,
		logLeavesLR,
		logLeavesR,
		logLeavesL,
		trunk,
		logLeaves,
		logBroke,
		trunkBroke,

		BLOCKS_COUNT,

	};
	std::uint8_t treeCol = 0;
	std::uint8_t treeRow = 0;
	
	void sanitize()
	{
		if (treeCol >= BLOCKS_COUNT)
		{
			treeCol = 0;
		}
	}
};