#include "wall.h"
#include "Game1.h"

namespace ApplesGame
{
	void InitWalls(Wall& wall, const Game& game)
	{
		wall.Side = GetRandomSize(WALL_MIN, WALL_MAX);
		wall.Position = { 0.f, 0.f };
		int borderSize = 3;
		wall.sprite.setTexture(game.wallTexture);
		wall.sprite.setTextureRect(sf::IntRect(borderSize, borderSize, (int)wall.Side.x - borderSize, (int)wall.Side.y - borderSize));
		// SetSpriteSize(wall.sprite, wall.Side.x, wall.Side.y);
		SetSpriteRelativeOrigin(wall.sprite, 0.5f, 0.5f);
		wall.sprite.setPosition(wall.Position.x, wall.Position.y);
		
		wall.border.setSize(sf::Vector2f(wall.Side.x, wall.Side.y));
		wall.border.setFillColor(sf::Color(77, 69, 58, 0));
		wall.border.setOrigin(wall.Side.x / 2.f, wall.Side.y / 2.f);
	}
	void DrawWall(Wall& wall, sf::RenderWindow& window)
	{
		wall.sprite.setPosition(wall.Position.x, wall.Position.y);
		wall.border.setPosition(wall.Position.x, wall.Position.y);
		window.draw(wall.border);
		window.draw(wall.sprite);
	}
}