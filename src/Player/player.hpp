#pragma once
#include "raylib.h"
#include "raymath.h"
#include <stdio.h>
#include <vector>
#include "World/world.hpp"
class PlayerCamera;

class Player {
public:
	//Construtor
	Player(Vector3 startPosition);

	void takeDamage(float damage);
	void update(PlayerCamera *camera);
	void draw();
	void changeYPosition(float y);
	void gravity(float* verticalSpeed, World *world);

	//Line que sai do player em uma direção x quando clicar
	void rayLineInteract(World* world, PlayerCamera* camera);

	//Funcoes auxiliares
	Vector3 getPosition() const { return position; };
	BoundingBox getHitbox() const { return hitbox; };
	bool isInGround() const { return inGround; }

	ChunkPos lastChunk;
	ChunkPos actual;

private:
	Vector3 position;
	BoundingBox hitbox;
	float hp;
	float speed;
	float damage;
	
	int cameraDist = 0; //1 é longe e 0 é primeira pessoa
	RayCollision coll;
	int hitBoxIndex;

	int rayDistanceMax = 196;
	Ray rayLine;
	bool inGround;
	bool active;
};