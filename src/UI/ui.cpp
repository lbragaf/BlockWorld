#include "ui.hpp"

UI::UI() {
	hotBarPos.x = (float)GetScreenWidth() * 0.3;
	hotBarPos.y = (float)GetScreenHeight() * 0.8;	
}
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
	DrawTextureEx(textureHotBar, hotBarPos, 0, 1, WHITE);
}

void UI::drawPaused() {
	DrawRectangle(0, 0, GetScreenWidth(), GetScreenHeight(), Fade(GRAY, 0.2f));
}
void UI::drawInfos(){
	DrawText(TextFormat("FPS: %.2f", (float)GetFPS()), 10, (float)GetScreenHeight()*0.15, 20, WHITE);
}