#include "hud.h"
#include "Game1.h"

namespace ApplesGame
{
	void InitHUD(HUD& hud, sf::Font& font)
	{
		sf::FloatRect labelSize;
		
		hud.menu.setFont(font);
		hud.menu.setCharacterSize(50);
		hud.menu.setStyle(sf::Text::Bold);
		hud.menu.setFillColor(sf::Color::White);
		hud.menu.setString("MENU\n");
		labelSize = hud.menu.getLocalBounds();
		hud.menu.setOrigin(labelSize.width / 2.f, 0.f);
		hud.menu.setPosition(SCREEN_WIDTH / 2.f, 20.f);
		
		hud.menuDirection.setFont(font);
		hud.menuDirection.setCharacterSize(25);
		hud.menuDirection.setStyle(sf::Text::Bold);
		hud.menuDirection.setFillColor(sf::Color::White);
		hud.menuDirection.setString("Press Space to go to menu\n");
		labelSize = hud.menuDirection.getLocalBounds();
		hud.menuDirection.setOrigin(labelSize.width / 2.f, 0.f);
		hud.menuDirection.setPosition(SCREEN_WIDTH / 2.f, SCREEN_HEIGHT - 40.f);

		hud.recordDirection.setFont(font);
		hud.recordDirection.setCharacterSize(25);
		hud.recordDirection.setStyle(sf::Text::Bold);
		hud.recordDirection.setFillColor(sf::Color::White);
		hud.recordDirection.setString("Press 0 to go to Leaderboard\n");
		hud.recordDirection.setOrigin(labelSize.width / 2.f, labelSize.height);
		hud.recordDirection.setPosition(SCREEN_WIDTH / 2.f, SCREEN_HEIGHT - 30.f);

		hud.recordName.setFont(font);
		hud.recordName.setCharacterSize(40);
		hud.recordName.setStyle(sf::Text::Bold);
		hud.recordName.setFillColor(sf::Color::Red);
		hud.recordName.setString("LEADERBOARD\n");
		labelSize = hud.recordName.getLocalBounds();
		hud.recordName.setOrigin(labelSize.width / 2.f, 0.f);
		hud.recordName.setPosition(SCREEN_WIDTH / 2.f, labelSize.height);

		hud.record1.setFont(font);
		hud.record1.setCharacterSize(30);
		hud.record1.setStyle(sf::Text::Regular);
		hud.record1.setFillColor(sf::Color::White);
		hud.record1.setPosition(200.f, 120.f);

		hud.record2.setFont(font);
		hud.record2.setCharacterSize(30);
		hud.record2.setStyle(sf::Text::Regular);
		hud.record2.setFillColor(sf::Color::White);
		hud.record2.setPosition(300.f, 120.f);

		hud.menuRestart.setFont(font);
		hud.menuRestart.setCharacterSize(25);
		hud.menuRestart.setStyle(sf::Text::Regular);
		hud.menuRestart.setFillColor(sf::Color::White);
		hud.menuRestart.setString("Press 1 to restart this gamemode\n\nPress 2 to return to Start Menu\n\n\n\nPress Esc to exit\n");
		labelSize = hud.menuRestart.getLocalBounds();
		hud.menuRestart.setOrigin(labelSize.width / 2.f, 0.f);
		hud.menuRestart.setPosition(SCREEN_WIDTH / 2.f, 100.f);

		hud.menuResume.setFont(font);
		hud.menuResume.setCharacterSize(25);
		hud.menuResume.setStyle(sf::Text::Regular);
		hud.menuResume.setFillColor(sf::Color::White);
		hud.menuResume.setString("Press 3 to resume game\n");
		hud.menuResume.setOrigin(labelSize.width / 2.f, 0.f);
		hud.menuResume.setPosition(SCREEN_WIDTH / 2.f, -5.f + labelSize.height);
		
		hud.gameState.setFont(font);
		hud.gameState.setCharacterSize(50);
		hud.gameState.setStyle(sf::Text::Bold);
		hud.gameState.setFillColor(sf::Color::Red);
		hud.gameState.setString("GET READY!\n");
		labelSize = hud.gameState.getLocalBounds();
		hud.gameState.setOrigin(labelSize.width/2.f, labelSize.height*0.75f);
		hud.gameState.setPosition(SCREEN_WIDTH / 2.f, SCREEN_HEIGHT / 2.f);

		hud.directions.setFont(font);
		hud.directions.setCharacterSize(20);
		hud.directions.setStyle(sf::Text::Regular);
		hud.directions.setFillColor(sf::Color(255,255,255,170));
		hud.directions.setOutlineColor(sf::Color::Black);
		hud.directions.setOutlineThickness(2);
		hud.directions.setString("Press arrows to change direction\n");
		hud.directions.setOrigin(labelSize.width / 2.f, 0.f);
		hud.directions.setPosition(SCREEN_WIDTH * 0.5f, SCREEN_HEIGHT/2.f);
		
		hud.appleCount.setFont(font);
		hud.appleCount.setCharacterSize(15);
		hud.appleCount.setStyle(sf::Text::Regular);
		hud.appleCount.setFillColor(sf::Color::Red);
		hud.appleCount.setOutlineColor(sf::Color::Black);
		hud.appleCount.setOutlineThickness(2);
		hud.appleCount.setPosition(10.0f, 5.0f);

		hud.timeCount.setFont(font);
		hud.timeCount.setCharacterSize(15);
		hud.timeCount.setStyle(sf::Text::Regular);
		hud.timeCount.setFillColor(sf::Color::Red);
		hud.timeCount.setOutlineColor(sf::Color::Black);
		hud.timeCount.setOutlineThickness(2);
		hud.timeCount.setPosition(10.0f, 25.0f);

		hud.backgroundStop.setSize(sf::Vector2f(SCREEN_WIDTH, SCREEN_HEIGHT));
		hud.backgroundStop.setFillColor(sf::Color(0, 0, 0, 190));
		hud.backgroundStop.setPosition(0, 0);
		InitStartMenu(hud, font);
	}
	void InitStartMenu(HUD& hud, sf::Font& font)
	{
		hud.startText.setFont(font);
		hud.startText.setCharacterSize(30);
		hud.startText.setStyle(sf::Text::Regular);
		hud.startText.setFillColor(sf::Color::White);
		hud.startText.setString("Choose your game settings:\nPress numpad for desired setting");
		sf::FloatRect labelSize = hud.startText.getLocalBounds();
		hud.startText.setOrigin(labelSize.width / 2.f, 0.f);
		hud.startText.setPosition(SCREEN_WIDTH / 2.f, 40.f);

		hud.mods[0][0].setString("1 - finite amount of apples");
		hud.mods[0][1].setString("2 - for infinite amount of apples");
		hud.mods[1][0].setString("3 - to increase apples amount");
		hud.mods[1][1].setString("4 - to lower apples amount");

		hud.mods[2][0].setString("5 - to set constant speed");
		hud.mods[2][1].setString("6 - to allow acceleration");
		hud.mods[3][0].setString("7 - for free field");
		hud.mods[3][1].setString("8 - for field with walls");
		for (int i = 0; i < NUM_MODS; ++i)
		{
			for (int j = 0; j < NUM_OPT; ++j)
			{
				hud.mods[i][j].setFont(font);
				hud.mods[i][j].setCharacterSize(25);
				hud.mods[i][j].setStyle(sf::Text::Regular);
				hud.mods[i][j].setFillColor(sf::Color(255, 255, 255, 150));
				hud.mods[i][j].setPosition(30.f + j*400.f, 200.f+i*40.f);
			}
		}
		hud.startGame.setFont(font);
		hud.startGame.setCharacterSize(30);
		hud.startGame.setStyle(sf::Text::Regular);
		hud.startGame.setFillColor(sf::Color::White);
		hud.startGame.setString("Press Return to start game\n");
		labelSize = hud.startGame.getLocalBounds();
		hud.startGame.setOrigin(labelSize.width / 2.f, labelSize.height);
		hud.startGame.setPosition(SCREEN_WIDTH / 2.f, SCREEN_HEIGHT-40.f);
	}

	void DrawStartDekstop(HUD& hud, sf::RenderWindow& window,const Game& game)
	{
		window.draw(hud.startText);
		for (int i = 0; i < NUM_MODS; ++i)
		{
			for (int j = 0; j < NUM_OPT; ++j)
			{
				window.draw(hud.mods[i][j]);
			}
		}
		window.draw(hud.startGame);
	}

	void DrawMenu(HUD& hud, sf::RenderWindow& window, const Game& game)
	{
		if (game.state & static_cast<uint8_t>(GameStatesBits::isGameStarted)) //game.isStarted
		{
			window.draw(hud.backgroundStop);
			window.draw(hud.menuResume);
		}
		window.draw(hud.menu);
		window.draw(hud.menuRestart);
	}

	void DrawHUD(HUD& hud, sf::RenderWindow& window, const Game& game)
	{
		std::ostringstream aCount;
		aCount << "Eaten apples: " << game.NumEatenApples;
		hud.appleCount.setString(aCount.str());
		hud.gameState.setString("GET READY!\n");

		if (game.gameTime < 0.f)
		{
			window.draw(hud.backgroundStop);
			window.draw(hud.menuDirection);
			window.draw(hud.directions);
			window.draw(hud.gameState);
		}
		else 
		{
			window.draw(hud.appleCount);
		}
	}

	void DrawRecord(HUD& hud, sf::RenderWindow& window, const Game& game)
	{
		window.draw(hud.recordName);
		hud.record1.setString("Player Name");
		hud.record2.setString("Score");
		hud.record1.setFillColor(sf::Color::Red);
		hud.record2.setFillColor(sf::Color::Red);
		hud.record1.setPosition(200.f, 150.f);
		hud.record2.setPosition(600.f, 150.f);
		window.draw(hud.record1);
		window.draw(hud.record2);

		std::ostringstream rStr;
		std::ostringstream rNum;

		int list = namesPick.size();


		for (int i = 0; i < list - 1; ++i)
		{
			rStr << (i + 1) << "\t\t\t" << game.record[i].first;
			rNum << game.record[i].second;
			hud.record1.setString(rStr.str());
			hud.record2.setString(rNum.str());
			hud.record1.setFillColor(sf::Color(255, 0 + i*60, 0, 255));
			hud.record2.setFillColor(sf::Color(255, 0 + i * 60, 0, 255));
			hud.record1.setPosition(150.f,150.f+(i+1)*45.f);
			hud.record2.setPosition(620.f, 150.f + (i + 1) * 45.f);
			window.draw(hud.record1);
			window.draw(hud.record2);
			rStr.str("");
			rNum.str("");
		}
		window.draw(hud.menuDirection);

	}

	void DrawGameOver(HUD& hud, sf::RenderWindow& window, const Game& game)
	{
		std::ostringstream tCount;
		float tFinal = (float)((int)(game.gameTime * 100.f)) / 100.f;
		tCount << "Result time: " << tFinal;

		std::ostringstream aCount;
		aCount << "Eaten apples: " << game.NumEatenApples;
		hud.appleCount.setString(aCount.str());

		hud.gameState.setString("GAME OVER!\n");

		hud.timeCount.setString(tCount.str());
		hud.directions.setString("Press arrows to change direction\n");

		window.draw(hud.backgroundStop);
		window.draw(hud.timeCount);
		window.draw(hud.gameState);
		window.draw(hud.appleCount);
		window.draw(hud.menuDirection);
		window.draw(hud.recordDirection);
		window.draw(hud.directions);
	}
}