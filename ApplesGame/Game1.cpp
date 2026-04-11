#include "Game1.h"
#include <cassert>

namespace ApplesGame
{
	void StartDesktop(Game& game, HUD& hud)
	{
		game.state = static_cast<uint8_t>(GameStatesBits::isGameBackToMain);
		for (int i = 0; i < NUM_MODS; ++i)
			{
				if (game.mode & 1 << i) hud.mods[i][1].setFillColor(sf::Color::White);
				else hud.mods[i][0].setFillColor(sf::Color::White);
			}
	}

	void Settings(Game& game, HUD& hud)
	{
		game.state = static_cast<uint8_t>(GameStatesBits::isGameBackToMain);		
		
		if (sf::Keyboard::isKeyPressed(sf::Keyboard::Num1)) game.mode = game.mode & ~static_cast<uint16_t>(GameSettingsBits::isGameInfinite) | static_cast<uint16_t>(GameSettingsBits::isNewMode);
		if (sf::Keyboard::isKeyPressed(sf::Keyboard::Num2)) game.mode = game.mode | static_cast<uint16_t>(GameSettingsBits::isGameInfinite) | static_cast<uint16_t>(GameSettingsBits::isNewMode);
		if (sf::Keyboard::isKeyPressed(sf::Keyboard::Num3)) game.mode = game.mode & ~static_cast<uint16_t>(GameSettingsBits::isGameEmptier) | static_cast<uint16_t>(GameSettingsBits::isNewMode);
		if (sf::Keyboard::isKeyPressed(sf::Keyboard::Num4)) game.mode = game.mode | static_cast<uint16_t>(GameSettingsBits::isGameEmptier) | static_cast<uint16_t>(GameSettingsBits::isNewMode);
		if (sf::Keyboard::isKeyPressed(sf::Keyboard::Num5)) game.mode = game.mode & ~static_cast<uint16_t>(GameSettingsBits::isGameWithAcceleration) | static_cast<uint16_t>(GameSettingsBits::isNewMode);
		if (sf::Keyboard::isKeyPressed(sf::Keyboard::Num6)) game.mode = game.mode | static_cast<uint16_t>(GameSettingsBits::isGameWithAcceleration) | static_cast<uint16_t>(GameSettingsBits::isNewMode);
		if (sf::Keyboard::isKeyPressed(sf::Keyboard::Num7)) game.mode = game.mode & ~static_cast<uint16_t>(GameSettingsBits::isGameWithWalls) | static_cast<uint16_t>(GameSettingsBits::isNewMode);
		if (sf::Keyboard::isKeyPressed(sf::Keyboard::Num8)) game.mode = game.mode | static_cast<uint16_t>(GameSettingsBits::isGameWithWalls) | static_cast<uint16_t>(GameSettingsBits::isNewMode);
		
		for (int i = 0; i < NUM_MODS; ++i)
		{
			if (game.mode & 1 << i)
			{
				hud.mods[i][1].setFillColor(sf::Color::White); hud.mods[i][0].setFillColor(sf::Color(255,255,255,150));
			}
			else { hud.mods[i][0].setFillColor(sf::Color::White); hud.mods[i][1].setFillColor(sf::Color(255, 255, 255, 150)); }
		}

		if (sf::Keyboard::isKeyPressed(sf::Keyboard::Return)) 
		{
			SetGame(game, hud);
		}
	}
	
	void SetWalls(Game& game)
	{
		for (int j = 0; j < NUM_WALL; ++j)
		{
			game.wall[j].Position = GetRandomPositionOnScreen(WALL_MIN, SCREEN_WIDTH, SCREEN_HEIGHT);

			for (int i = -1; i < j; ++i)
			{
				if (i == -1) i = 0; //отсечение поиска члена массива с несуществующим индексом -1
				if (i != j && (isCollided(1, game.wall[j].Position, game.wall[j].Side, game.wall[i].Position, game.wall[i].Side, 30.f) ||
					isCollided(1, game.wall[j].Position, game.wall[j].Side, { SCREEN_WIDTH / 2, SCREEN_HEIGHT / 2 }, { 150.f, 150.f }, 0.f)) || //запрет на появление вокруг стартовой позиции
					j == 0 && isCollided(1, game.wall[j].Position, game.wall[j].Side, { SCREEN_WIDTH / 2, SCREEN_HEIGHT / 2 }, { 7.f * PLAYER_SIZE, 7.f * PLAYER_SIZE }, 0.f))
				{
					game.wall[j].Position = GetRandomPositionOnScreen(WALL_MIN, SCREEN_WIDTH, SCREEN_HEIGHT);
					i = -1;//при переназначении координат очередной стенки цикл проверки пересечений с предыдущими членами массива начинается заново
				}
			}
		}
	}

	void SetRecord(Game& game)
	{
		int min = 0;
		int max = 20;

		game.record[NUM_PLAYERS-1] = { namesPick[NUM_PLAYERS-1], 0 };

		if (game.mode & static_cast<uint16_t>(GameSettingsBits::isGameInfinite))
		{
			min = 30; max = 100;
		}
		else if (game.mode & static_cast<uint16_t>(GameSettingsBits::isGameEmptier))
		{
			min = 10; max = 19;
		}
		else 
		{
			min = 10; max = 49;
		}

		for (int i = 0; i < NUM_PLAYERS-1; ++i)
		{
			game.record[i].score = min + rand() % (max-min);
			game.record[i].name = namesPick[i];
		}

		game.mode &= ~static_cast<uint16_t>(GameSettingsBits::isNewMode);
	}

	void SetGame(Game& game, HUD& hud)
	{
		game.sound.stop();

		if (game.mode & static_cast<uint16_t>(GameSettingsBits::isNewMode))
		{
			SetRecord(game);
		}

		delete[] game.apple;
		if (game.mode & static_cast<uint16_t>(GameSettingsBits::isGameEmptier)) game.numApples = 20;
		else game.numApples = 50;
		//Apple* apple = new Apple[numApples];
		game.apple = new Apple[game.numApples];

		game.NumEatenApples = 0;
		game.gameTime = -1.f; //delay time before start moving
		InitPlayer(game.player, game);
		
		if (game.mode & static_cast<uint16_t>(GameSettingsBits::isGameWithWalls))
		{
			for (int j = 0; j < NUM_WALL; ++j)
			{
				InitWalls(game.wall[j], game);
			}
			SetWalls(game); 
		}
		for (int i = 0; i < game.numApples; ++i)
		{
			InitApple(game.apple[i], game);
			SetApple(game.apple[i], game);
		}
		game.state = static_cast<uint8_t>(GameStatesBits::isGameStarted);
	}

	void InitGame(Game& game, HUD& hud)
	{
		assert(game.playerTexture.loadFromFile(RESOURCES_PATH + "\\Player.png"));

		assert(game.appleTexture.loadFromFile(RESOURCES_PATH + "\\Apple.png"));

		assert(game.wallTexture.loadFromFile(RESOURCES_PATH + "\\Bricks.png"));

		assert(game.bufferEat.loadFromFile(RESOURCES_PATH + "\\AppleEat.wav"));

		assert(game.bufferStop.loadFromFile(RESOURCES_PATH + "\\Death.wav"));

		assert(game.font.loadFromFile(RESOURCES_PATH + "\\Fonts/Roboto-Regular.ttf"));

		game.sound.setVolume(40.f);
		InitHUD(hud, game.font);
		StartDesktop(game, hud);
	}
	
	void Menu(Game& game, HUD& hud)
	{
		game.state |= static_cast<uint8_t>(GameStatesBits::isGamePaused);
		game.state &= ~(static_cast<uint8_t>(GameStatesBits::isGameRecordShow));
		
		//game.isFinished = false; //TWO BOOLS
		//game.isPaused = true;

		if (sf::Keyboard::isKeyPressed(sf::Keyboard::Num3) && (game.state & static_cast<uint8_t>(GameStatesBits::isGameStarted))) game.state ^= (static_cast<uint8_t>(GameStatesBits::isGamePaused)); 
		else if (sf::Keyboard::isKeyPressed(sf::Keyboard::Num1))
		{
			SetGame(game, hud);
		}
		else if (sf::Keyboard::isKeyPressed(sf::Keyboard::Num2))
		{
			sf::sleep(sf::seconds(0.2f)); 
			Settings(game, hud);
		}
	}

	void UpdateRecord(Game& game)
	{
		for (int j = 0; j < NUM_PLAYERS-1;++j)
		for (int i = 0; i+1 < NUM_PLAYERS-j; ++i)
		{
			if (game.record[i].score < game.record[i + 1].score)
			{
				Record temp = game.record[i];
				game.record[i] = game.record[i + 1];
				game.record[i + 1] = temp;
			}
		}
	}

	void EndGame(Game& game)
	{
		game.state ^= static_cast<uint8_t>(GameStatesBits::isGameStarted);
		game.player.Speed = 0.f;
		for (int i = 0; i < NUM_PLAYERS; ++i)
		{
			if (game.record[i].name == "Player")
			{
				game.record[i].score = game.NumEatenApples;
				i = NUM_PLAYERS - 1;
			}
		}

		if (!(game.mode & static_cast<uint16_t>(GameSettingsBits::isGameInfinite)) && game.NumEatenApples == game.numApples) { game.sound.play(); }
		else 
		{
			game.sound.setBuffer(game.bufferStop);
			game.sound.play();
		}
		UpdateRecord(game);
	}

	void UpdateGame(Game& game, HUD& hud, float dTime)
	{
		if (game.state & static_cast<uint8_t>(GameStatesBits::isGameBackToMain))
		{
			Settings(game, hud);
		}
		else if (game.state & static_cast<uint8_t>(GameStatesBits::isGamePaused)) Menu(game, hud); 
		else if (game.state & static_cast<uint8_t>(GameStatesBits::isGameStarted)) 
		{
			game.gameTime += dTime;
			if (game.gameTime >= 0.f)
			{
				UpdatePlayerPosition(game.player, dTime, game);
				//проверка съедания яблок в результате движения игрока
				for (int i = 0; i < game.numApples; ++i)
				{
					if ((game.apple[i].state == static_cast<uint8_t>(AppleStateBits::isHere)) && isCollided(2, game.apple[i].Position, {SIZE_APPLES,SIZE_APPLES}, game.player.Position, game.player.Side, 0.f))
					{
						++game.NumEatenApples;
						game.sound.setBuffer(game.bufferEat);
						game.sound.play();
						if (game.mode & static_cast<uint16_t>(GameSettingsBits::isGameInfinite)) SetApple(game.apple[i], game);
						else game.apple[i].state = static_cast<uint8_t>(AppleStateBits::isEaten);
					}
				}
				//остановка движения при столкновении со стенками
				if (game.mode & static_cast<uint16_t>(GameSettingsBits::isGameWithWalls)) for (int j = 0; j < NUM_WALL; ++j)
				{
					for (int j = 0; j < NUM_WALL; ++j)
					{
						if (isCollided(1, game.player.Position, game.player.Side, game.wall[j].Position, game.wall[j].Side, -3.f))
						{
							EndGame(game);
						}
					}
				}
				//остановка движения при столкновении с границами экрана
				if (isCollided(3, game.player.Position, game.player.Side, { SCREEN_WIDTH / 2,SCREEN_HEIGHT / 2 }, { -SCREEN_WIDTH,-SCREEN_HEIGHT }, 0.f))
				{
					EndGame(game);
				}
				//stopgame if no apples left
				if (!(game.mode & static_cast<uint16_t>(GameSettingsBits::isGameInfinite)) && game.NumEatenApples == game.numApples)
				{	
					EndGame(game);
				}
			}
		}
		else //if (game.state ^ (static_cast<uint8_t>(GameStatesBits::isGameStarted)))
		{
			if (sf::Keyboard::isKeyPressed(sf::Keyboard::Num0)) game.state |= (static_cast<uint8_t>(GameStatesBits::isGameRecordShow));
		}
	}

	void DrawGame(Game& game, sf::RenderWindow& window)
	{
		if (game.mode & static_cast<uint16_t>(GameSettingsBits::isGameWithWalls)) for (int j = 0; j < NUM_WALL; ++j)
		{
			DrawWall(game.wall[j], window);
		}

		for (int i = 0; i < game.numApples; ++i)
		{
			if ((game.apple[i].state == static_cast<uint8_t>(AppleStateBits::isHere))) DrawApple(game.apple[i], window);
		}
		//обновляется параметр расположения шейпа после изменения позиции в результате движения
		DrawPlayer(game.player, window);
	}

	void DrawWindow(Game& game, sf::RenderWindow& window, HUD& hud)
	{
		if (game.state & static_cast<uint8_t>(GameStatesBits::isGameBackToMain))
		{
			DrawStartDekstop(hud, window, game);
		}
		else
		{
			if (game.state ^ static_cast<uint8_t>(GameStatesBits::isGamePaused) && game.state ^ static_cast<uint8_t>(GameStatesBits::isGameRecordShow)) DrawGame(game, window); //  game.isStarted || !game.isPaused || game.isFinished 

			if (game.state & static_cast<uint8_t>(GameStatesBits::isGameStarted)) // game.isStarted && !game.isPaused  
			{
				DrawHUD(hud, window, game);
			}

			if (game.state & static_cast<uint8_t>(GameStatesBits::isGamePaused)) //  game.isPaused
			{
				DrawMenu(hud, window, game);
			}
			else if (game.state ^ static_cast<uint8_t>(GameStatesBits::isGameStarted)) // game.isFinished  
			{
				if (game.state & (static_cast<uint8_t>(GameStatesBits::isGameRecordShow))) DrawRecord(hud, window, game);
				else DrawGameOver(hud, window, game);
			}
		}
	}

	void DeinGame(Game& game)
	{
		delete[] game.apple;
		delete[] game.wall;
	}
}

