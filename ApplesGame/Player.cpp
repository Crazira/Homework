#include "Player.h"
#include "Game1.h"

namespace ApplesGame
{
	void InitPlayer(Player& player, const Game& game)
	{
		player.Position = { SCREEN_WIDTH / 2.f , SCREEN_HEIGHT / 2.f };
		player.Speed = INIT_SPEED;
		player.Direction = Direction::Right;
		player.sprite.setTexture(game.playerTexture);
		SetSpriteSize(player.sprite, PLAYER_SIZE, PLAYER_SIZE);
		SetSpriteRelativeOrigin(player.sprite, 0.5f, 0.5f);
		player.sprite.setPosition(player.Position.x, player.Position.y);
		player.sprite.setRotation(0.f);
		player.Side = { PLAYER_SIZE, PLAYER_SIZE };
	}
	void UpdatePlayerPosition(Player& player, float dTime, const Game& game)
	{
		//реакция на нажатие стрелок - переключение направления
				// тип переменной клавиша - проверка события нажатия клавиши (задана логическая переменная на нажатие)
		if (sf::Keyboard::isKeyPressed(sf::Keyboard::Right)) player.Direction = Direction::Right;
		else if (sf::Keyboard::isKeyPressed(sf::Keyboard::Up)) player.Direction = Direction::Up;
		else if (sf::Keyboard::isKeyPressed(sf::Keyboard::Left)) player.Direction = Direction::Left;
		else if (sf::Keyboard::isKeyPressed(sf::Keyboard::Down)) player.Direction = Direction::Down;

		//зависимость скорости и ускорения от числа съеденных яблок
		if (game.mode & static_cast<uint16_t>(GameSettingsBits::isGameWithAcceleration))
		{
			float accel = -1.f / ((float)game.NumEatenApples + 1.4f) * game.numApples + ACCELERATION;
			player.Speed += accel * dTime;
		}
		else player.Speed = INIT_SPEED * 1.3;

		//изменение координат в зависимости от направления
		switch (player.Direction)
		{
		case Direction::Right:
		{
			player.Position.x += dTime * player.Speed;
			SetSpriteSize(player.sprite, PLAYER_SIZE, PLAYER_SIZE);
			player.sprite.setRotation(0.f);
			break;
		}
		case Direction::Up:
		{
			player.Position.y -= dTime * player.Speed; 
			SetSpriteSize(player.sprite, PLAYER_SIZE, PLAYER_SIZE);
			player.sprite.setRotation(270.f);
			break;
		}
		case Direction::Left:
		{
			player.Position.x -= dTime * player.Speed; 
			SetSpriteSize(player.sprite, -PLAYER_SIZE, PLAYER_SIZE); //to mirror texture instead of rotating downside
			player.sprite.setRotation(0.f);
			break;
		}
		case Direction::Down:
		{
			player.Position.y += dTime * player.Speed; 
			SetSpriteSize(player.sprite, PLAYER_SIZE, PLAYER_SIZE);
			player.sprite.setRotation(90.f);
			break;
		}
		}
	}
	void DrawPlayer(Player& player, sf::RenderWindow& window)
	{
		player.sprite.setPosition(player.Position.x, player.Position.y);
		window.draw(player.sprite); //отрисовывается аватар игрока
	}
}