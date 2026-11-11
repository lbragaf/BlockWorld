#include "raylib.h"
#include "Player/player.hpp"
#include "Player/camera.hpp"
#include "World/world.hpp"
#include <vector>
#define WIDTH 1600
#define HEIGHT 900

Player player({ 300.0f, 500, 10.0f });
PlayerCamera camera(player.getPosition());
World world;

int main(void) {
	SetConfigFlags(FLAG_VSYNC_HINT | FLAG_WINDOW_HIGHDPI);
	InitWindow(WIDTH, HEIGHT, "Kuxisajdn");

	int timerTotalPassed = 0;
	float verticalSpeed = 0;
	int x, z;
	ChunkPos temp;


	SetTargetFPS(60);
	DisableCursor();

	while (!WindowShouldClose()) {
		//Contador de tempo
		timerTotalPassed++;
		
		DrawText(TextFormat("%d", timerTotalPassed / 60), WIDTH / 1.95, 30, 30, WHITE);

		int xxx;
		if (player.isInGround()) xxx = 1; else xxx = 0;
		printf("\nCHAO: %d\n", xxx);
		//Funcoes de update e auxiliares
		/*
		player.actual = world.hashCoord(player.getPosition());
		world.needLoadChunk(&player, player.actual);*/
		world.callChunkFunctions(&player);
		world.checkCollisionWithAir();

		camera.update(player.getPosition());	
		player.update(&camera);
		player.gravity(&verticalSpeed, &world);
		player.rayLineInteract(&world, &camera);
		
		BeginDrawing();
		ClearBackground(SKYBLUE);

		BeginMode3D(camera.getCamera());

		world.drawTest(&player);

		player.draw();

		EndMode3D();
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
		EndDrawing();
	}
	CloseWindow();
	return 0;
}