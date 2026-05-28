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
}
