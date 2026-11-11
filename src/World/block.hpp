#pragma once
#include "raylib.h"

typedef enum {
	AIR,
	GRASS,
	DIRT,
	STONE,
	SAND,
	WOOD,
	BEDROCK
}TypeBlock;

typedef struct {
	BoundingBox box;
	bool boxSet = false;
	bool draw = false;
	TypeBlock type = AIR;
}Block;