#pragma once
#include "Constants.h"
#include "Game.h"
#include "UI.h"

namespace ApplesGame
{
	sf::Font InitFont()
	{
		sf::Font font;
		font.loadFromFile(RESOURCES_PATH + "\\Fonts\\arial.ttf");
		return font;
	}

	sf::Text InitLabel(sf::Font& font)
	{
		sf::Text uiLabel;
		uiLabel.setFont(font);
		uiLabel.setCharacterSize(14);
		uiLabel.setString("Scores: 0");
		uiLabel.setFillColor(sf::Color::White);
		uiLabel.setPosition(20, 20);
		return uiLabel;
	}

	void InitUI(Game& game)
	{
		game.numEatenApples = 0;
		game.ui.font = InitFont();
		game.ui.label = InitLabel(game.ui.font);
		if (game.isPaused) {
			game.ui.control1.setTexture(game.keyOneTexture);
			game.ui.control1.setPosition(20, SCREEN_HEIGHT - 80);
			game.ui.control1.scale(sf::Vector2f(0.5f, 0.5f));

			game.controlOneText.setFont(game.ui.font);
			game.controlOneText.setFillColor(sf::Color::White);
			game.controlOneText.setPosition(50, SCREEN_HEIGHT - 80);
			game.controlOneText.setCharacterSize(14);

			game.ui.control2.setTexture(game.keyTwoTexture);
			game.ui.control2.setPosition(20, SCREEN_HEIGHT - 50);
			game.ui.control2.scale(sf::Vector2f(0.5f, 0.5f));

			game.controlTwoText.setFont(game.ui.font);
			game.controlTwoText.setFillColor(sf::Color::White);
			game.controlTwoText.setPosition(50, SCREEN_HEIGHT - 50);
			game.controlTwoText.setCharacterSize(14);
		}
	}

	void ShowGameOverLabel(Game& game)
	{
		game.ui.label.setString("GAME OVER");
		game.ui.label.setFillColor(sf::Color::Red);
		game.ui.label.setCharacterSize(50);

	}

	struct Game;

	void IncreaseScoreCounter(Game& game)
	{
		++game.numEatenApples;
		game.ui.label.setString("Scores: " + std::to_string(game.numEatenApples));
	}

	void UpdateModeLabel(Game& game)
	{
		if (game.gameModeBitMask & (1 << 0)) {
			game.controlOneText.setString("NUMPAD. Endless game: ON");
		}
		else {
			game.controlOneText.setString("NUMPAD. Endless game: OFF");
		}
		if (game.gameModeBitMask & (1 << 1)) {
			game.controlTwoText.setString("NUMPAD. Acceleration when eating an apple: ON");
		}
		else {
			game.controlTwoText.setString("NUMPAD. Acceleration when eating an apple: OFF");
		}
	}
}
