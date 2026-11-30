#include "raylib.h"
#include <stdio.h>
#include "Player/player.hpp"
#include "Player/camera.hpp"
#include "World/world.hpp"
#include "UI/ui.hpp"
#include <vector>
#define WIDTH 1600
#define HEIGHT 900

Player player({ 300.0f, 500, 10.0f });
PlayerCamera camera(player.getPosition());
World world;
UI ui;

int main(void) {
	SetConfigFlags(FLAG_VSYNC_HINT | FLAG_WINDOW_HIGHDPI);
	InitWindow(WIDTH, HEIGHT, "BlockWorld");

	int timerTotalPassed = 0;
	float verticalSpeed = 0;
	int x, z;
	ChunkPos temp;


	SetTargetFPS(60);
	DisableCursor();

	while (!WindowShouldClose()) {

    //Controle da pausa
    if (IsKeyPressed(KEY_F1) && ui.playing) {
        ui.paused = !ui.paused;
    }

    //Update com playing true
    if (!ui.paused && ui.playing) {
        timerTotalPassed++;

        world.callChunkFunctions(&player);
        world.checkCollisionWithAir();
        camera.update(player.getPosition());
        player.update(&camera);
        player.gravity(&verticalSpeed, &world);
        player.rayLineInteract(&world, &camera);
    }

    BeginDrawing();
    ClearBackground(SKYBLUE);

    BeginMode3D(camera.getCamera());

    if (!ui.paused && ui.playing) {
        world.drawTest(&player);
        player.draw();
    }

    EndMode3D();

    //Interface 2D da Pausa
    if (ui.paused && ui.playing) {
        ui.drawPaused();
    }
    else if (!ui.paused && ui.playing) {
        ui.drawAim();
        ui.drawHotBar();
    }

    DrawText(TextFormat("%d", timerTotalPassed / 60),
        WIDTH / 1.95, 30, 30, WHITE);

    EndDrawing();
	}
	CloseWindow();
	return 0;
}