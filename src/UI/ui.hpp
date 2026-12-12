#include "raylib.h"

typedef enum {
	PLAYING,
	DIED,
	PAUSED
} GameState;

typedef struct PauseButtons {
	Rectangle continuar;
	Rectangle exit;
	Rectangle options;
} PauseButtons;

class UI {
public:
	UI();
	void drawAim();
	void drawHotBar();
	void drawPaused();
	void drawInfos();

	bool playing = true;
	bool died;
	bool paused = false;
};
