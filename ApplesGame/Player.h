#pragma once
#include <SFML/Graphics.hpp>
#include "Math.h"
#include "Constants.h"

namespace ApplesGame
{
	//вид переменной - перечисление направлений
	enum class Direction : int
	{
		Right = 0,
		Up,
		Left,
		Down
	};
	struct Player
	{
		Position2D Position;
		float Speed = INIT_SPEED;
		Direction Direction = Direction::Right;
		//sf::RectangleShape Shape; //тип переменной прямоугольный шейп
		Vector2D Side;

		sf::Sprite sprite;

		
	};
	struct Game;

	void InitPlayer(Player& player, const Game& game);
	void UpdatePlayerPosition(Player& player, float dTime, const Game& game);
	void DrawPlayer(Player& player, sf::RenderWindow& window);
}