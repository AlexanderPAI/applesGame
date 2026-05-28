#pragma once
#include <SFML/Graphics.hpp>

namespace ApplesGame
{
	struct UI{
		sf::Font font;
		sf::Text label;
		sf::Sprite control1;
		sf::Sprite control2;
	};

	sf::Font InitFont();
	sf::Text InitLabel(sf::Font& font);
	void InitUI(Game& game);
	void ShowGameOverLabel(Game& game);

	struct Game;

	void IncreaseScoreCounter(Game& game);
	void UpdateModeLabel(Game& game);
}
