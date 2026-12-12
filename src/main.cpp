#include "raylib.h"
#include <stdio.h>
#include "Player/player.hpp"
#include "Player/camera.hpp"
#include "World/world.hpp"
#include "UI/ui.hpp"
#include <vector>
#include "rlgl.h"
#define WIDTH 1600
#define HEIGHT 900

Player player({ 0,500,0 });
PlayerCamera camera(player.getPosition());
World world;
UI ui;

int main(void) {
	SetConfigFlags(FLAG_VSYNC_HINT | FLAG_WINDOW_HIGHDPI);
	InitWindow(WIDTH, HEIGHT, "BlockWorld");

	float verticalSpeed = 0;

	SetTargetFPS(60);
	DisableCursor();

    world.loadModels();
	while (!WindowShouldClose()) {

    //Controle da pausa
    if (IsKeyPressed(KEY_F1) && ui.playing) {
        ui.paused = !ui.paused;
    }

    //Update com playing true
    if (!ui.paused && ui.playing) {

        world.callChunkFunctions(&player);
        world.checkCollisionWithAir();
        camera.update(player.getPosition());
        player.update(&camera);
        player.gravity(&verticalSpeed, &world);
        player.rayLineInteract(&world, &camera);
    }

    BeginDrawing();
    ClearBackground(SKYBLUE);
    
    rlSetClipPlanes(0.05f, 5000.0f);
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
        ui.drawInfos();
    }

    EndDrawing();
	}
	world.unloadModels();
	CloseWindow();
	return 0;
}
