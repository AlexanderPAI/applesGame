#pragma once
#include <cassert>
#include "Game.h"
#include "Events.h"
#include "UI.h"
#include "Math.h"

namespace ApplesGame
{
	void initGame(Game& game)
	{
		// GAME INITIALIZATION
		// Init game data
		game.isPaused = true;
		game.isGameOver = false;
		game.pauseTime = 5.f;
		game.numEatenApples = 0;

		assert(game.playerTexture.loadFromFile(RESOURCES_PATH + "\\Textures\\Player.png"));
		assert(game.appleTexture.loadFromFile(RESOURCES_PATH + "\\Textures\\pixel_apple.png"));
		assert(game.stoneTexture.loadFromFile(RESOURCES_PATH + "\\Textures\\Rock.png"));
		assert(game.keyOneTexture.loadFromFile(RESOURCES_PATH + "\\Textures\\key_one.png"));
		assert(game.keyTwoTexture.loadFromFile(RESOURCES_PATH + "\\Textures\\key_two.png"));

		// buffer has lifetime
		game.appleEatSoundBuffer.loadFromFile(RESOURCES_PATH + "\\Sounds\\AppleEat.wav");   
		game.appleEatSound.setBuffer(game.appleEatSoundBuffer);
		game.deathSoundBuffer.loadFromFile(RESOURCES_PATH + "\\Sounds\\Death.wav");
		game.deathSound.setBuffer(game.deathSoundBuffer);
		
		 
		// Game Modes
		//game.gameMode.endlessGame = true;
		//game.gameMode.variableSpeed = true;
		UI ui;
		game.ui = ui;

		GenerateRandomNumApples(game);
		InitUI(game);
		InitPlayer(game.player, game);
		InitApples(game);
		InitStones(game);
	}

	void updateGame(Game& game, float deltaTime)
	{
		if (!game.isPaused)
		{
			IsKeyPressedToRotatePlayer(game.player);
			MovingPlayer(game.player, deltaTime);

			IsEventEatApple(game);
			IsEventPlayerBorderCollition(game);
			IsEventPlayerStoneCollition(game);

			// Restart
			if (game.isGameOver)
			{
				restartGame(game);
				game.deathSound.play();
				ShowGameOverLabel(game);
			}
		}
		else
		{
			UpdateModeLabel(game);
			game.pauseTimeLeft -= deltaTime;
			if (game.pauseTimeLeft <= 0.f)
			{
				game.isPaused = false;
				InitUI(game);
			}
		}
	}

	void deinitializeGame(Game& game)
	{

	}

	void restartGame(Game& game)
	{
		delete[] game.apples;
		game.isPaused = true;
		game.pauseTimeLeft = game.pauseTime;
		initGame(game);
	}

	void renderGame(Game& game, sf::RenderWindow& window)
	{
		// Logic of drawing frame

		RenderPlayer(game.player, window);
		RenderApples(game, window);
		RenderStones(game, window);

		window.draw(game.ui.label);
		if (game.isPaused) {
			window.draw(game.ui.control1);
			window.draw(game.controlOneText);
			window.draw(game.ui.control2);
			window.draw(game.controlTwoText);
			
		}
	}
}
