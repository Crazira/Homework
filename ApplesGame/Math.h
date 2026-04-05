#pragma once
#include <SFML/Graphics.hpp>

namespace ApplesGame
{
	//тип структура, позволяет создать свой вид переменных
	struct Vector2D
	{
		float x = 0.f;
		float y = 0.f;
	};
	//синонимизация классов переменных - позиция точки - это вектор
	typedef Vector2D Position2D;

	Position2D GetRandomPositionOnScreen(float minBorder, float screenWidth, float screenHeight);
	Vector2D GetRandomSize(float min, float max);
	bool isCollided(int S, Position2D posFig1, Vector2D sizeFig1, Position2D posFig2, Vector2D sizeFig2, float k);
	void SetSpriteSize(sf::Sprite& sprite, float desiredWidth, float desiredHeight);
	void SetSpriteRelativeOrigin(sf::Sprite& sprite, float originX, float originY);
}