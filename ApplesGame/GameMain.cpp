#pragma once
#include <SFML/Graphics.hpp>
#include <SFML/Audio.hpp>
#include "Apple.h"
#include "Constants.h"
#include "Game.h"

int main()
{
	using namespace ApplesGame;

	int seed = (int)time(nullptr);
	srand(seed);

	// Init window
	sf::RenderWindow window(sf::VideoMode(SCREEN_WIDTH, SCREEN_HEIGHT), "Apples game!");

	// Init game
	Game game;
	initGame(game);

	// Sync time
	sf::Clock gameClock;
	float lastTime = gameClock.getElapsedTime().asSeconds();

	// Game Loop
	while (window.isOpen())
	{
		// Get deltaTime
		float currentTime = gameClock.getElapsedTime().asSeconds();
		float deltaTime = currentTime - lastTime;
		lastTime = currentTime;

		// Read events
		sf::Event event;
		while (window.pollEvent(event))
		{
			if (event.type == sf::Event::Closed)
				window.close();

			// по-хорошему, сюда нужно перенести обработку нажатия всех клавиш
			if (event.type == sf::Event::KeyPressed) {
				if (event.key.code == sf::Keyboard::Numpad1)
				{
					game.gameMode.endlessGame = !game.gameMode.endlessGame;
				}
				if (event.key.code == sf::Keyboard::Numpad2)
				{
					game.gameMode.variableSpeed = !game.gameMode.variableSpeed;
				}
			}
		}

		// Update game state
		updateGame(game, deltaTime);

		// Render game
		window.clear();
		renderGame(game, window);
		window.display();
	}

	// Deinitialization
	deinitializeGame(game);
	return 0;
}

//void IsKeyPressedEndlessMode(Game& game)
//{
//	if (sf::Keyboard::isKeyPressed(sf::Keyboard::Numpad1)) {
//		game.gameMode.endlessGame = !game.gameMode.endlessGame;
//	}
//}
//void IsKeyPressedAccelerationMode(Game& game)
//{
//	if (sf::Keyboard::isKeyPressed(sf::Keyboard::Numpad2)) {
//		game.gameMode.variableSpeed = !game.gameMode.variableSpeed;
//	}
//}