#pragma once
#include <vector>
#include <blocks.h>
#include <asserts.h>

template < typename T>
struct GameMap
{

	int w = 0;
	int h = 0;

	std::vector<T> mapData;

	void create(int w, int h);
	T& getBlocUnsafe(int x, int y);
	T* getBlockSafe(int x, int y);
	int desertStart = 0;
	int desertEnd = 0;

	//if this is true, the world was modified
	bool shouldSave = 0;

};

template <typename T>
void GameMap<T>::create(int w, int h)
{
	*this = {}; //reset data
	mapData.resize(w * h);

	this->w = w;
	this->h = h;

	for (auto& e : mapData) { e = {}; }	//clear block data
}

template <typename T>
T& GameMap<T>::getBlocUnsafe(int x, int y)
{
	permaAssertCommentDevelopement(mapData.size() == w * h, "Map data not initialized");
	permaAssertCommentDevelopement(x >= 0 && y >= 0 && x < w && y < h, "getBlocUnsafe out of bounds error");

	return mapData[x + y * w];
}

template <typename T>
T* GameMap<T>::getBlockSafe(int x, int y)
{
	permaAssertCommentDevelopement(mapData.size() == w * h, "Map data is not initialized");
	if (x < 0 || y < 0 || x >= w || y >= h) { return nullptr; }

	return &mapData[x + y * w];
}

