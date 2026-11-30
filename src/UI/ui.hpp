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

	bool playing = true;
	bool died;
	bool paused = false;
private:
	Texture2D textureHotBar;
	Vector2 hotBarPos;
};
