#include "raylib.h"
#include <string>
#include <thread>
#include <utility>
#include <vector>
#include <iostream>
#include <deque>
#include <time.h>
#include "raylib.h"

const float screenWidth = 2000.0;
const float gridSize    = 50.0;
const float squareSize  = screenWidth / gridSize;

enum class Direction {
	Up,
	Down,
	Left,
	Right
};

float gridToPos(int grid){
	return grid * squareSize;
}

void drawGameOver(int score){
	const float boxWidth = 400;
	const float boxHeight = 200;
	int boxX = screenWidth/2 - boxWidth/2;
	int boxY = screenWidth/2 - boxHeight/2;
	DrawRectangleRounded({(float)boxX, (float)boxY, (float)boxWidth, (float)boxHeight}, 0.2f, 8, DARKGRAY);

	std::string msg = "Game Over - Score: " + std::to_string(score);
	int fontSize = 50;
	float msgWidth = MeasureText(msg.c_str(), fontSize);

	DrawText(msg.c_str(), screenWidth/2 - msgWidth/2, boxY + 50, fontSize, RED);
}

int main() {

    const float moveInterval = 0.1f;
    float moveTimer = 0.0f;

    Direction direction = Direction::Up;
    
    InitWindow(screenWidth, screenWidth, "Snake");
    SetTargetFPS(60);

    float head_x = gridToPos(gridSize / 2);
    float head_y = gridToPos(gridSize / 2);

    float food_x = gridToPos(10);
    float food_y = gridToPos(10);

    int snakeLength = 1;

    std::deque<Rectangle> snake;
    
    bool isFood = false;
    Rectangle food; 

    bool gameOver = false;

    snake.push_back(Rectangle{head_x, head_y, squareSize, squareSize});

    while (!WindowShouldClose()) {
	

	if(! gameOver){

		float dt = GetFrameTime();
		moveTimer += dt;

		BeginDrawing();
		ClearBackground(BLACK);

		if(IsKeyDown(KEY_W) || IsKeyDown(KEY_UP)) {
			direction = Direction::Up;
		} else if(IsKeyDown(KEY_S) || IsKeyDown(KEY_DOWN)) {
			direction = Direction::Down;
		} else if(IsKeyDown(KEY_A) || IsKeyDown(KEY_LEFT)) {
			direction = Direction::Left;
		} else if(IsKeyDown(KEY_D) || IsKeyDown(KEY_RIGHT)) {
			direction = Direction::Right;
		}

		if(moveTimer >= moveInterval){
			moveTimer -= moveInterval;

			switch(direction){
				case Direction::Up: 
					head_y -= squareSize;
					break;
				case Direction::Down:
					head_y += squareSize;
					break;
				case Direction::Left:
					head_x -= squareSize;
					break;
				case Direction::Right:
					head_x += squareSize;
					break;
			}	
			snake.push_front(Rectangle{head_x, head_y, squareSize, squareSize});

		}
		
		if(snake.size() > snakeLength){
			snake.pop_back();
		}

		for(int i = 0; i < snake.size(); i ++){
			// Draw the snake. 	
			DrawRectangleRec(snake[i], GREEN);

			// Check the snake for collision with self. 
			if(i != 0){
				if(CheckCollisionRecs(snake[0], snake[i])){
					gameOver = true;
				}
			}

		}
		
		if(CheckCollisionRecs(snake.front(), food) && isFood == true){
			isFood = false;
			snakeLength += 1;
		}

		if(isFood){
			DrawRectangleRec(food, RED);
		} else if (! isFood) {
			int randomX = GetRandomValue(0, gridSize - 1);
			int randomY = GetRandomValue(0, gridSize - 1);
			food = {gridToPos(randomX), gridToPos(randomY), squareSize, squareSize};
			isFood = true;
		}
	} else {
		drawGameOver(snakeLength);	
	}

	EndDrawing();

    }

    CloseWindow();
    return 0;
}
