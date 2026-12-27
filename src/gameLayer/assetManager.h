#pragma once
#include <raylib.h>
#include <unordered_map>

struct AssetManager
{

	Texture2D dirt = {};
	Texture2D textures = {};
	Texture2D frame = {};
	Texture2D treeTextures = {};
	Texture2D player = {};
	Texture2D backgroundForest = {};
	Texture2D slime = {};
	Texture2D items = {};

	Texture2D forestBG = {};
	Texture2D desertBG = {};
	Texture2D snowBG = {};
	Texture2D caveBG = {};
	
	//player UI stuff
	Texture2D hearts = {};


	std::unordered_map<int, Texture2D> frontArmor;
	std::unordered_map<int, Texture2D> backArmor;
	std::unordered_map<int, Texture2D> feetArmor;
	std::unordered_map<int, Texture2D> headArmor;

	void loadAll();

	Texture2D getHeadTexture(int item);
	Texture2D getBackTexture(int item);
	Texture2D getFeetTexture(int item);
	Texture2D getFrontTexture(int item);
};