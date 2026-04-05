#pragma once
#include <SFML/Graphics.hpp>
#include "Constants.h"
#include <sstream>

namespace ApplesGame
{
	struct HUD
	{
		sf::Text appleCount;
		
		sf::Text menu;
		sf::Text menuDirection;
		sf::Text menuRestart;
		sf::Text menuResume;
		sf::RectangleShape backgroundStop;
		sf::Text directions;

		sf::Text startText;
		sf::Text mods[NUM_MODS][NUM_OPT];
		sf::Text startGame;

		sf::Text gameOver;
		sf::Text timeCount;
	};
	struct Game;

	void InitHUD(HUD& hud, sf::Font& font);
	void InitStartMenu(HUD& hud, sf::Font& font);

	void DrawStartDekstop(HUD& hud, sf::RenderWindow& window,const Game& game);
	void DrawMenu(HUD& hud, sf::RenderWindow& window, const Game& game);
	void DrawHUD(HUD& hud, sf::RenderWindow& window, const Game& game);
	void DrawGameOver(HUD& hud, sf::RenderWindow& window, const Game& game);
}