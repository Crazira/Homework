#pragma once
#include <string>
#include <vector>

namespace ApplesGame
{
	const std::string RESOURCES_PATH = "Resources/";
	const int SCREEN_WIDTH = 800;
	const int SCREEN_HEIGHT = 600;
	const float INIT_SPEED = 150.f; //начальная скорость
	const float PLAYER_SIZE = 30.f; //размер стороны (квадрата) аватара игрока
	const float ACCELERATION = 15.f; //ускорение
	//const int NUM_APPLES = 20;
	const float SIZE_APPLES = 20.f;
	const float WALL_MIN = 10.f;
	const float WALL_MAX = 70.f;
	const int NUM_WALL = 15;

	const int NUM_MODS = 4;
	const int NUM_OPT = 2;

	const std::vector<std::string> namesPick = { "Dasha", "Pavel", "Oksana", "Misha", "Lena", "Player" };
	const size_t list = namesPick.size();
}