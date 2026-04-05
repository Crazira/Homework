// ©2023, XYZ School. All rights reserved.
// Authored by Aleksandr Rybalka (polterageist@gmail.com)

#include <SFML/Graphics.hpp>
#include <SFML/Audio.hpp>
#include "Game1.h"


int main()
{
	using namespace ApplesGame;
	int seed = (int)time(nullptr);
	//функция возвращает текущее календарное время
	srand(seed);

	/*sf::Font font;
	if (!font.loadFromFile(RESOURCES_PATH + "\\Fonts/Roboto-Regular.ttf")) return EXIT_FAILURE;*/
		
	sf::RenderWindow window(sf::VideoMode(SCREEN_WIDTH, SCREEN_HEIGHT), "Apples game");
	//тип переменной для задания окна консоли, параметры окна - переменная типа видео (параметры размеры окна), название окна 
	
	//game initialization
	Game game;
	HUD hud;
	InitGame(game, hud);

	sf::Clock gameClock; //тип переменной, отсчитывающей время от инициализации
	float lastTime = gameClock.getElapsedTime().asSeconds(); //возвращает число прошедшего времени в секундах
	
	//main loop
	while (window.isOpen())
	{
		//дельта времени, прошедшего между итерациями цикла
		float currentTime = gameClock.getElapsedTime().asSeconds();
		float dTime = currentTime - lastTime;
		lastTime = currentTime;
		//read events
		sf::Event event;
		while (window.pollEvent(event))
		{
			if (event.type == sf::Event::Closed)
			{
				window.close();
				break;
			}
			if (event.type == sf::Event::KeyPressed && event.key.code == sf::Keyboard::Escape)
			{
				window.close();
				break;
			}
			if (event.type == sf::Event::KeyPressed && event.key.code == sf::Keyboard::Space)
			{
				Menu(game, hud); //change to game pause and offer selection to resume/restart this mode/back to main/exit
				continue;
			}
		}
		//update game state
		UpdateGame(game, hud, dTime);

		window.clear();
		//draw game
		DrawWindow(game, window, hud);
		//окно показывает все нарисованное выше
		window.display();
	}
	
	DeinGame(game);
	return 0;
}
