#pragma once
#include <SFML/Graphics.hpp>
#include <SFML/Audio.hpp>
#include <cstdint>
#include "Math.h"
#include "Constants.h"
#include "Player.h"
#include "wall.h"
#include "apple.h"
#include "hud.h"
#include <map>
#include <vector>

namespace ApplesGame
{

	enum class GameStatesBits
	{
		isGamePaused = 1 << 0,
		isGameStarted = 1 << 1,
		isGameRecordShow = 1 << 2,
		isGameBackToMain = 1 << 3
	};

	enum class GameSettingsBits
	{
		isGameInfinite = 1<<0,
		isGameEmptier = 1 << 1,
		isGameWithAcceleration = 1<<2,
		isGameWithWalls = 1<<3,	
		isNewMode = 1<<4
	};

	struct Game
	{
		//global game data
		/*bool isFinished = false; //THREE BOOLS
		bool isPaused = false;
		bool isStarted = false;*/
		
		uint8_t state = static_cast<uint8_t>(GameStatesBits::isGameBackToMain);
		uint16_t mode = static_cast<uint8_t>(GameSettingsBits::isNewMode);

		float gameTime = 0.f;
		int NumEatenApples = 0;
		//player data
		Player player;
		//walls data
		Wall wall[NUM_WALL];
		//apples data
		int numApples = 0;
		Apple* apple = new Apple[numApples];
		//Apple apple[numApples]; //change to dynamic array

		std::map<std::string, int> data;
		std::vector<std::pair<std::string, int>> record;

		sf::Texture playerTexture;
		sf::Texture appleTexture;
		sf::Texture wallTexture;

		sf::SoundBuffer bufferEat;
		sf::SoundBuffer bufferStop;
		sf::Sound sound;

		sf::Font font;
	};

	void StartDesktop(Game& game, HUD& hud);
	void Settings(Game& game, HUD& hud);
	void SetWalls(Game& game);
	void SetRecord(Game& game);
	void SetGame(Game& game, HUD& hud);
	void InitGame(Game& game, HUD& hud);
	void Menu(Game& game, HUD& hud);
	void EndGame(Game& game);
	void UpdateGame(Game& game, HUD& hud, float dTime);
	void UpdateRecord(Game& game);
	void DrawWindow(Game& game, sf::RenderWindow& window, HUD& hud);
	void DrawGame(Game& game, sf::RenderWindow& window);
	void DeinGame(Game& game);
}

