#include "raylib.h"
#include <utility>
#include <vector>
#include <iostream>
#include <deque>
#include <time.h>
#include "raylib.h"

enum class Direction {
	Up,
	Down,
	Left,
	Right
};

int main() {
    double screenWidth = 2000.0;
    double gridSize    = 50.0;
    double squareSize  = screenWidth / gridSize;

    const float moveInterval = 0.1f;
    float moveTimer = 0.0f;

    Direction direction = Direction::Up;
    
    InitWindow(screenWidth, screenWidth, "Snake");
    SetTargetFPS(60);

    int head_x = 1000;
    int head_y = 1000;

    int snakeLength = 1;

    std::deque<std::tuple<double, double>> snake;

    snake.push_back({head_x, head_y});


    while (!WindowShouldClose()) {
	float dt = GetFrameTime();
	moveTimer += dt;

	// UpdateCamera(&camera, CAMERA_FREE);

        BeginDrawing();
        ClearBackground(BLACK);
        // DrawRectangle(head_x, head_y, squareSize, squareSize, GREEN);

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
    		snake.push_back({head_x, head_y});
	
		if(snake.size() > snakeLength){
			snake.pop_front();
		}
	}
	
	for(std::tuple<double, double> block : snake){
		DrawRectangle(std::get<0>(block), std::get<1>(block), squareSize, squareSize, GREEN);
	}
	
        // DrawGrid(squareSize, 1.0f);

	EndDrawing();
    }

    CloseWindow();
    return 0;
}
