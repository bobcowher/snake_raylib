#ifndef SNAKE_H
#define SNAKE_H

#include "raylib.h"
#include <string>
#include <thread>
#include <utility>
#include <vector>
#include <iostream>
#include <deque>
#include <time.h>

enum class Direction {
	Up,
	Down,
	Left,
	Right
};


class Snake {

private:
	const float screenWidth = 2000.0;
	const float gridSize    = 50.0;
	const float squareSize  = screenWidth / gridSize;

	const float moveInterval = 0.1f;
	float moveTimer = 0.0f;

	Direction direction = Direction::Up;

	float head_x;
	float head_y;

	float food_x;
	float food_y;

	int snakeLength = 1;

	std::deque<Rectangle> snake;

	bool isFood = false;
	Rectangle food; 

	bool gameOver = false;

public:
	Snake();
	void drawGameOver(int score);
	float gridToPos(int grid);
	void mainLoop();

};

#endif

