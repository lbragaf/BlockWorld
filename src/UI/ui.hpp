#include "raylib.h"

typedef enum {
	PLAYING,
	DIED,
	PAUSED
};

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
private:
	Texture2D textureHotBar;
	Vector2 hotBarPos;
};