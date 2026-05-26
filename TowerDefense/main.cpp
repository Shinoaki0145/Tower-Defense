#define STB_IMAGE_IMPLEMENTATION

#include "game.h"
#include <time.h>

int main() {
	srand(time(0));
	Game* game = Game::getInstance();
	game->startGame();

	Game::removeInstance();
	return 0;
}