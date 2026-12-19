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
		sapling,
		snowBlueRuby,
		blueRubyBlock,
		door,
		jar,
		table,
		wordrobe,
		bookShelf,
		snowBricks,
		iceTable,
		iceWardrobe,
		iceBookShelf,
		icePlatform,
		sandTable,
		sandWardrobe,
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

	bool IsCollidable() 
	{
		switch (type)
		{
		case air:
		case leaves:
		case platform:
		case workBench:
		case painting:
		case sapling:
		case door:
		case jar:
		case table:
		case wordrobe:
		case bookShelf:
		case icePlatform:
		case iceTable:
		case iceWardrobe:
		case iceBookShelf:
		case sandPlatform:
		case sandTable:
		case sandWardrobe:
		case sandBookShelf:
		case bonePlatform:
		case boneBench:
		case boneWordrobe:
		case boneBookShelf:
		case woodLog:
			return false;
		default:
			return true;


		}
		return false;
	}
};

//bool isCollidable(int type) {return ...;}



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