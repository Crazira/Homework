#include "Math.h"
#include <cstdlib>

namespace ApplesGame
{
	Position2D GetRandomPositionOnScreen(float minBorder, float screenWidth, float screenHeight)
	{
		Position2D randPosition;
		randPosition.x = minBorder / 2.f + rand() / (float)RAND_MAX * (screenWidth - minBorder);
		randPosition.y = minBorder / 2.f + rand() / (float)RAND_MAX * (screenHeight - minBorder);
		return randPosition;
	}
	Vector2D GetRandomSize(float min, float max)
	{
		Vector2D randSize;
		randSize.x = min + rand() / (float)RAND_MAX * (max - min);
		randSize.y = min + rand() / (float)RAND_MAX * (max - min);
		return randSize;
	}

	bool isCollided(int S, Position2D posFig1, Vector2D sizeFig1, Position2D posFig2, Vector2D sizeFig2, float k)
	{
		//S - способ сравнения: 1 - между прямоугольниками, 2 - между кругами, 3 - пересечение изнутри

		float dX = (float)fabs(posFig1.x - posFig2.x);
		float dY = (float)fabs(posFig1.y - posFig2.y);
		float a1a2 = (sizeFig1.x + sizeFig2.x + k) / 2.f;
		float b1b2 = (sizeFig1.y + sizeFig2.y + k) / 2.f;
		float dV = 0.f;
		switch (S)
		{
		case 1: { return (dX < a1a2 && dY < b1b2); break; }
		case 2: { dV = dX * dX + dY * dY; return (dV < a1a2 * b1b2); break; }
		case 3: { return (dX > -a1a2 || dY > -b1b2); break; }
		default: return false;
		}
	}
	void SetSpriteSize(sf::Sprite& sprite, float desiredWidth, float desiredHeight)
	{
		sf::FloatRect spriteRect = sprite.getLocalBounds();
		sf::Vector2f scale = { desiredWidth / spriteRect.width, desiredHeight / spriteRect.height };
		sprite.setScale(scale);
	}
	void SetSpriteRelativeOrigin(sf::Sprite& sprite, float originX, float originY)
	{
		sf::FloatRect spriteRect = sprite.getLocalBounds();
		sprite.setOrigin(originX * spriteRect.width, originY * spriteRect.height);
	}
}