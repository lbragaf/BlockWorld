#pragma once
#include "raylib.h"
#include "block.hpp"
#include <vector>
#include <array>

const int CHUNK_X_LENGTH = 16;
const int CHUNK_Z_LENGTH = 16;
const int CHUNK_Y_LENGTH = 96;
const int CHUNK_MAX_BLOCKS = CHUNK_X_LENGTH * CHUNK_Z_LENGTH * CHUNK_Y_LENGTH;

typedef struct Chunk {
	std::array<Block, CHUNK_MAX_BLOCKS> blocks;
	std::vector<int> visibleBlocks;
	BoundingBox chunkBox;
	Mesh mesh = { 0 };
	bool dirty = false;
	bool loaded = true;	
} Chunk;
