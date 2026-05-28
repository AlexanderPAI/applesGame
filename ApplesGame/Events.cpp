#include "Constants.h"
#include "Game.h"
#include "UI.h"
#include "Events.h"

namespace ApplesGame
{
	void IsEventEatApple(Game& game)
	{
		for (int i = 0; i < game.numApples; ++i)
		{
			if (IsCircleCollide(game.player.position, { PLAYER_SIZE, PLAYER_SIZE }, game.apples[i].position, { APPLE_SIZE, APPLE_SIZE }))
			{
				game.appleEatSound.play();
				if (game.gameModeBitMask & (1 << 0))
				{
					InitApple(game.apples[i], SCREEN_WIDTH, SCREEN_HEIGHT, game);
				}
				else
				{
					game.apples[i] = game.apples[game.numApples - 1]; // в памяти хранится ссылка на первый элемент массива - так мы достаем ссылку на последний элемент массива - съеденное яблоко перезаписывается последним в массиве
					--game.numApples; // а здесь уменьшаем количество яблок, которое отрисовывается
				}
				IncreaseScoreCounter(game);
				if (game.gameModeBitMask & (1 << 1))
				{
					game.player.speed += game.player.acceleration;
				}
			}
		}
	}

	void IsEventPlayerBorderCollition(Game& game)
	{
		if (game.player.position.x - PLAYER_SIZE / 2.f <= 0.f || game.player.position.x + PLAYER_SIZE / 2.f >= SCREEN_WIDTH || game.player.position.y - PLAYER_SIZE / 2.f <= 0.f || game.player.position.y + PLAYER_SIZE / 2.f >= SCREEN_HEIGHT)
		{
			game.isGameOver = true;
		}
	}

	void IsEventPlayerStoneCollition(Game& game)
	{
		for (int i = 0; i < NUM_STONES; ++i)
		{
			if (IsRectangleCollide(game.player.position, { PLAYER_SIZE, PLAYER_SIZE }, game.stones[i].position, { STONE_SIZE, STONE_SIZE }))
			{
				game.isGameOver = true;
			}
		}
	}
}
