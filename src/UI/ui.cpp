#include "ui.hpp"

UI::UI() {}
void UI::drawAim() {
	DrawLine(
		GetScreenWidth() * 0.49f,
		GetScreenHeight() * 0.50f,
		GetScreenWidth() * 0.51f,
		GetScreenHeight() * 0.50f,
		RAYWHITE
	);
	DrawLine(
		GetScreenWidth() * 0.50f,
		GetScreenHeight() * 0.485f,
		GetScreenWidth() * 0.50f,
		GetScreenHeight() * 0.515f,
		RAYWHITE
	);
}

void UI::drawHotBar() {
	int width = 9 * 54;
	int x = (GetScreenWidth() - width) / 2;
	int y = GetScreenHeight() - 75;
	DrawRectangle(x, y, width, 54, Fade(BLACK, 0.65f));
	for (int i = 0; i < 9; i++) {
		DrawRectangleLines(x + i * 54, y, 54, 54, i == 0 ? YELLOW : LIGHTGRAY);
	}
}

void UI::drawPaused() {
	DrawRectangle(0, 0, GetScreenWidth(), GetScreenHeight(), Fade(GRAY, 0.2f));
}
void UI::drawInfos(){
	DrawText(TextFormat("FPS: %.2f", (float)GetFPS()), 10, (float)GetScreenHeight()*0.15, 20, WHITE);
}
