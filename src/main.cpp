#include "raylib.h"
#include <vector>
#include <iostream>
#include <time.h>
#include "raylib.h"

int main() {
    int screenWidth = 2000;
    InitWindow(screenWidth, screenWidth, "Snake");
    SetTargetFPS(60);

    int head_x = 1000;
    int head_y = 1000;

    while (!WindowShouldClose()) {

	// UpdateCamera(&camera, CAMERA_FREE);

        BeginDrawing();
        ClearBackground(BLACK);
        DrawRectangle(head_x, head_y, 60, 60, GREEN);

	if(IsKeyDown(KEY_W) || IsKeyDown(KEY_UP)) {
		head_y -= 10;
	} else if(IsKeyDown(KEY_S) || IsKeyDown(KEY_DOWN)) {
		head_y += 10;
	} else if(IsKeyDown(KEY_A) || IsKeyDown(KEY_LEFT)) {
		head_x -= 10;
	} else if(IsKeyDown(KEY_D) || IsKeyDown(KEY_RIGHT)) {
		head_x += 10;
	}

        DrawGrid(100, 1.0f);

	EndDrawing();
    }

    CloseWindow();
    return 0;
}
