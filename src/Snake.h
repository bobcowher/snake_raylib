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
	const float virtualScreenSize = 2000.0;
	const float gridSize    = 50.0;
	const float squareSize  = virtualScreenSize / gridSize;
	
	const float gameOverBoxWidth = 600;
	const float gameOverBoxHeight = 200;

	const float moveInterval = 0.1f;
	
	const int gameOverFontSize = 50;
	
 	const int buttonBoxWidth = (gameOverBoxWidth / 2) - 10;
	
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

	RenderTexture2D target;

public:
	Snake();
	void drawGameOver(int score);
	float gridToPos(int grid);
	bool mainLoop();
	bool drawExit();
	bool drawNewGame();

};

#endif

