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
UIEngine mainMenuButtons;
DrawBackground backgroundForMainMenu;
//GamePlay gamePlay is currently in gamePlay.h
bool gamePlayRunning = false;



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
	Audio::update();
	updateSettings();
	//return gamePlay.updateGame(assetManager);
	
	ClearBackground({ 0,0,0,255 });

	if(!gamePlayRunning)
	{
		//animate menu background
		Camera2D c = {};
		c.offset = { GetScreenWidth() / 2.0f, GetScreenHeight() / 2.0f };
		c.target = Vector2{ 200,500 };
		c.zoom = 20;
		backgroundForMainMenu.draw(GetFrameTime(), assetManager, c, { 1000, 1000 });


		mainMenuButtons.addTitle("Bing Bong's Great Adventure");
		if (mainMenuButtons.addButton("Start Game"))
		{
			gamePlayRunning = true;
			gamePlay = {};
			gamePlay.initGame();
		}
		mainMenuButtons.addButton("Settings");

		if (mainMenuButtons.addButton("Exit"))
		{
			return false;
		}

		mainMenuButtons.updateAndRender();
		return true;
	}
	else
	{
		return gamePlay.updateGame(assetManager);
	}
	return true;
}

void closeGame()
{
}