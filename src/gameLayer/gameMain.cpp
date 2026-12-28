#include <raylib.h>
#include "gameMain.h"
#include <fstream>
#include <asserts.h>
#include <assetManager.h>
#include "settings.h"
#include "audio.h"
#include "ui.h"

#include "gamePlay.h"



AssetManager assetManager;

//GamePlay gamePlay;


bool initGame()
{
	Audio::init();
	assetManager.loadAll();
	loadSettings();

	gamePlay.initGame();

	return true;


	return true;
}

bool updateGame()
{
	return gamePlay.updateGame(assetManager);
	//return true
}

void closeGame()
{
}