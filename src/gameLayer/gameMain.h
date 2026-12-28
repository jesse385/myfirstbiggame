


bool initGame();
bool updateGame();
void closeGame();

struct GameState
{
	enum
	{
		title,
		playing,
		settings,
		exit,
	};

};