#include "Snake.h"

Snake::Snake(){

InitWindow(screenSize, screenSize, "Snake");
SetTargetFPS(60);

head_x = gridToPos(gridSize / 2);
head_y = gridToPos(gridSize / 2);

food_x = gridToPos(10);
food_y = gridToPos(10);

snake.push_back(Rectangle{head_x, head_y, squareSize, squareSize});

}

void Snake::drawGameOver(int score){
	const float boxWidth = 600;
	const float boxHeight = 200;
	int boxX = screenSize/2 - boxWidth/2;
	int boxY = screenSize/2 - boxHeight/2;
	DrawRectangleRounded({(float)boxX, (float)boxY, (float)boxWidth, (float)boxHeight}, 0.2f, 8, DARKGRAY);

	std::string msg = "Game Over - Score: " + std::to_string(score);
	int fontSize = 50;
	float msgWidth = MeasureText(msg.c_str(), fontSize);

	DrawText(msg.c_str(), screenSize/2 - msgWidth/2, boxY + 80, fontSize, RED);
}

float Snake::gridToPos(int grid){
	return grid * squareSize;
}

void Snake::mainLoop(){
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

			if(head_x - squareSize < 0 || head_x >= screenSize ||
			   head_y - squareSize < 0 || head_y >= screenSize){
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
	}

	EndDrawing();

    }
    
    CloseWindow();

}
