#pragma once
#include <SFML/Graphics.hpp>
#include <SFML/Audio.hpp>
#include "Apple.h"
#include "Constants.h"
#include "Math.h"
#include "Player.h"
#include "Stone.h"
#include "UI.h"

namespace ApplesGame
{
	struct GameMode
	{
		bool endlessGame = false;
		bool variableSpeed = false;
	};

	struct Game
	{
		int numApplesMin = NUM_APPLES_MIN;
		int numApplesMax = NUM_APPLES_MAX;
		int numApples;

		Player player;
		Apple* apples = nullptr;
		Stone stones[NUM_STONES];

		// Global game data
		bool isGameOver = false;
		bool isPaused = false;
		float pauseTime = 5.f;
		float pauseTimeLeft = 5.f;
		int numEatenApples = 0;

		GameMode gameMode;

		// UI
		UI ui;
		//sf::Text gameOver;
		sf::Text controlOneText;
		sf::Text controlTwoText;

		// Resources
		sf::Texture playerTexture;
		sf::Texture appleTexture;
		sf::Texture stoneTexture;
		sf::Texture keyOneTexture;
		sf::Texture keyTwoTexture;

		// Sounds
		sf::SoundBuffer appleEatSoundBuffer;
		sf::SoundBuffer deathSoundBuffer;
		sf::Sound appleEatSound;
		sf::Sound deathSound;
	};

	void initGame(Game& game);

	void updateGame(Game& game, float deltaTime);

	void deinitializeGame(Game& game);

	void restartGame(Game& game);

	void renderGame(Game& game, sf::RenderWindow& window);
}
