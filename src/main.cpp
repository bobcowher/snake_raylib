#include "Snake.h"

int main() {

    bool keepPlaying = true;
    
    while(keepPlaying){
    	Snake game;
	keepPlaying = game.mainLoop();
    }

    return 0;
}
