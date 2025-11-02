#include "raylib.h"
#include <utility>
#include <vector>
#include <iostream>
#include <deque>
#include <time.h>
#include "raylib.h"

int main() {
    double screenWidth = 2000.0;
    double gridSize    = 50.0;
    double squareSize  = screenWidth / gridSize;

    const float moveInterval = 0.15f;
    float moveTimer = 0.0f;
    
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
	for(std::tuple<double, double> block : snake){
		DrawRectangle(std::get<0>(block), std::get<1>(block), squareSize, squareSize, GREEN);
	}

	if(IsKeyDown(KEY_W) || IsKeyDown(KEY_UP)) {
		head_y -= squareSize;
	} else if(IsKeyDown(KEY_S) || IsKeyDown(KEY_DOWN)) {
		head_y += squareSize;
	} else if(IsKeyDown(KEY_A) || IsKeyDown(KEY_LEFT)) {
		head_x -= squareSize;
	} else if(IsKeyDown(KEY_D) || IsKeyDown(KEY_RIGHT)) {
		head_x += squareSize;
	}
    
    	snake.push_back({head_x, head_y});
	
	if(snake.size() > snakeLength){
		snake.pop_front();
	}

        // DrawGrid(squareSize, 1.0f);

	EndDrawing();
    }

    CloseWindow();
    return 0;
}
