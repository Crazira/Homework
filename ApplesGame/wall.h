#pragma once
#include <SFML/Graphics.hpp>
#include "Math.h"
#include "Constants.h"

namespace ApplesGame
{
	struct Wall
	{
		Vector2D Side;
		sf::RectangleShape border;
		Position2D Position;
		sf::Sprite sprite;
	};
	struct Game;

	void InitWalls(Wall& wall, const Game& game);
	void DrawWall(Wall& wall, sf::RenderWindow& window);
}