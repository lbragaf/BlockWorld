#pragma once
#include "raylib.h"
#include "block.hpp"
#include <vector>
#include <array>

typedef struct Chunk {
	std::array<Block, 4096> blocks;
	BoundingBox chunkBox;
	Mesh mesh;
	bool dirty = false;
	bool loaded = true;	
} Chunk;