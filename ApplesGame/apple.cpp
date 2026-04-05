#include "apple.h"
#include "Game1.h"

namespace ApplesGame
{
	void InitApple(Apple& apple, const Game& game)
	{
		apple.Position = { 0.f,0.f };
		/*apple.Shape.setRadius((SIZE_APPLES - 1.f) / 2.f);
		apple.Shape.setFillColor(sf::Color(58, 176, 63));
		apple.Shape.setOutlineColor(sf::Color(200, 255, 200, 160));
		apple.Shape.setOutlineThickness(1);
		apple.Shape.setOrigin(SIZE_APPLES / 2.f, SIZE_APPLES / 2.f);*/
		apple.state = static_cast<uint8_t>(AppleStateBits::isHere);
		
		apple.sprite.setTexture(game.appleTexture);
		SetSpriteSize(apple.sprite, SIZE_APPLES, SIZE_APPLES);
		SetSpriteRelativeOrigin(apple.sprite, 0.5f, 0.5f);
		apple.sprite.setPosition(apple.Position.x, apple.Position.y);
	}

	void SetApple(Apple& apple, const Game& game)
	{
		apple.Position = GetRandomPositionOnScreen(SIZE_APPLES, SCREEN_WIDTH, SCREEN_HEIGHT);
		if (game.mode & static_cast<uint16_t>(GameSettingsBits::isGameWithWalls)) for (int j = -1; j < NUM_WALL; ++j)
		{
			if (j == -1) j = 0;

			if (isCollided(1, game.wall[j].Position, game.wall[j].Side, apple.Position, { SIZE_APPLES,SIZE_APPLES }, 0.f))
			{
				apple.Position = GetRandomPositionOnScreen(SIZE_APPLES, SCREEN_WIDTH, SCREEN_HEIGHT);
				j = -1;
			}
		}
	}

	void DrawApple(Apple& apple, sf::RenderWindow& window)
	{
		apple.sprite.setPosition(apple.Position.x, apple.Position.y);
		window.draw(apple.sprite);
	}
}