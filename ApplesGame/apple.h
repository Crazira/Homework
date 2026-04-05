#pragma once

#include <SFML/Graphics.hpp>
#include "Math.h"
#include "Constants.h"

namespace ApplesGame
{
	enum class AppleStateBits
	{
		isHere = 0,
		isEaten = 1
	};
	
	struct Apple
	{
		Position2D Position;
		//sf::CircleShape Shape;
		sf::Sprite sprite;
		uint8_t state = 0;
	};
	struct Game;

	void InitApple(Apple& apple, const Game& game);
	void SetApple(Apple& apple, const Game& game);
	void DrawApple(Apple& apple, sf::RenderWindow& window);
}