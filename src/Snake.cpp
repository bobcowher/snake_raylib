#include "Snake.h"
#include <raylib.h>

Snake::Snake(){

InitWindow(virtualScreenSize, virtualScreenSize, "Snake");

// create a virtual render target
target = LoadRenderTexture(virtualScreenSize, virtualScreenSize);
SetTextureFilter(target.texture, TEXTURE_FILTER_POINT);

// Set FPS
SetTargetFPS(60);

head_x = gridToPos(gridSize / 2);
head_y = gridToPos(gridSize / 2);

food_x = gridToPos(10);
food_y = gridToPos(10);

snake.push_back(Rectangle{head_x, head_y, squareSize, squareSize});

}

void Snake::drawGameOver(int score){

	// Game Over Box
	int boxX = virtualScreenSize/2 - gameOverBoxWidth/2;
	int boxY = virtualScreenSize/2 - 400;

	DrawRectangleRounded({(float)boxX, (float)boxY, (float)gameOverBoxWidth, (float)gameOverBoxHeight}, 0.2f, 8, DARKGRAY);

	std::string msg = "Game Over - Score: " + std::to_string(score);
	int gameOverFontSize = 50;
	float msgWidth = MeasureText(msg.c_str(), gameOverFontSize);

	DrawText(msg.c_str(), virtualScreenSize/2 - msgWidth/2, boxY + 80, gameOverFontSize, RED);

}

bool Snake::drawExit(){
	// Exit Box
	int exitBoxX = virtualScreenSize/2 - gameOverBoxWidth/2;
	int exitBoxY = virtualScreenSize/2 - 100;

	
	DrawRectangleRounded({(float)exitBoxX, (float)exitBoxY, (float)buttonBoxWidth, (float)gameOverBoxHeight}, 0.2f, 8, DARKGRAY);
	
	std::string exitText = "Exit";
	float exitTextWidth = MeasureText(exitText.c_str(), gameOverFontSize);
	int exitTextX = exitBoxX + (buttonBoxWidth - exitTextWidth) / 2;
	int exitTextY = exitBoxY + (gameOverBoxHeight - gameOverFontSize) / 2;
	DrawText(exitText.c_str(), exitTextX, exitTextY, gameOverFontSize, WHITE);
	
	Rectangle bounds = {(float)exitBoxX, (float)exitBoxY, float(buttonBoxWidth), float(gameOverBoxHeight)};

	bool hovered = CheckCollisionPointRec(GetMousePosition(), bounds);

	if(hovered && IsMouseButtonPressed(MOUSE_LEFT_BUTTON)){
		return true;
	} else {
		return false;	
	}
}

bool Snake::drawNewGame(){
	// Play Again Box
	int playAgainBoxX = virtualScreenSize/2 + 10;
	int playAgainBoxY = virtualScreenSize/2 - 100;
	
	DrawRectangleRounded({(float)playAgainBoxX, (float)playAgainBoxY, (float)buttonBoxWidth, (float)gameOverBoxHeight}, 0.2f, 8, DARKGRAY);
	
	std::string playAgainText = "Play Again";
	float playAgainTextWidth = MeasureText(playAgainText.c_str(), gameOverFontSize);
	int playAgainTextX = playAgainBoxX + (buttonBoxWidth - playAgainTextWidth) / 2;
	int playAgainTextY = playAgainBoxY + (gameOverBoxHeight - gameOverFontSize) / 2;
	DrawText(playAgainText.c_str(), playAgainTextX, playAgainTextY, gameOverFontSize, WHITE);
	
	Rectangle bounds = {(float)playAgainBoxX, (float)playAgainBoxY, float(buttonBoxWidth), float(gameOverBoxHeight)};

	bool hovered = CheckCollisionPointRec(GetMousePosition(), bounds);

	if(hovered && IsMouseButtonPressed(MOUSE_LEFT_BUTTON)){
		return true;
	} else {
		return false;	
	}
}

float Snake::gridToPos(int grid){
	return grid * squareSize;
}

bool Snake::mainLoop(){
    while (!WindowShouldClose()) {
	

	if(! gameOver){

		float dt = GetFrameTime();
		moveTimer += dt;

		BeginTextureMode(target);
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

			if(head_x - squareSize < 0 || head_x >= virtualScreenSize ||
			   head_y - squareSize < 0 || head_y >= virtualScreenSize){
				gameOver = true;
				std::cout << head_x << std::endl;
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
		this->drawGameOver(snakeLength);
		
		if(this->drawExit()){
			break;
		}

		if(this->drawNewGame()){
			return true;
		}
	}

	EndTextureMode();

	BeginDrawing();
	ClearBackground(BLACK);
	DrawTextureRec(target.texture, {0, 0, (float)target.texture.width, -(float)target.texture.height}, {0, 0}, WHITE);
	EndDrawing();
		
    }
    
    UnloadRenderTexture(target);
    CloseWindow();
    return false;

}
