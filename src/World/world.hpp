#pragma once
#include "raylib.h"
#include "chunk.hpp"
#include "block.hpp"
#include <unordered_map>
#include <functional>
#include <vector>
#include "Noise/FastNoiseLite.h"

class Player;

typedef enum ChunkNumber{
// 2x+1 numero total // Numero de pontos = 4x
	CHUNK_0,
	CHUNK_1,
	CHUNK_2,
	CHUNK_3,
	CHUNK_4,
	CHUNK_5,
	CHUNK_6,
	CHUNK_7,
	CHUNK_8,
	CHUNK_9,
	CHUNK_10,
	CHUNK_20 = 20,
	CHUNK_30 = 30,
	CHUNK_40 = 40,
	CHUNK_50 = 50,
	CHUNK_60 = 60,
} ChunkNumber;

typedef struct ChunkPos {
	int x, z;
	
	bool operator==(const ChunkPos& convert) const {
		return x == convert.x && z == convert.z;
	}
	bool operator!=(const ChunkPos& convert) const {
		return x != convert.x || z != convert.z;
	}
}ChunkPos;


typedef struct ChunkPosHash {
	std::size_t operator()(const ChunkPos& pos) const {
		return std::hash<int>()(pos.x) ^ (std::hash<int>()(pos.z) << 1);
	}
}ChunkPosHash;

typedef struct BlockModels{
	Model grass;
	Model dirt;
	Model dirtWithGrass;
	Model stone;
	Model lava;
} BlockModels;

class World {
public:
	void drawTest(Player* player);
	void generateChunk(ChunkPos chunkPos);
	void needLoadChunk(Player* player, ChunkPos temp);
	void callChunkFunctions(Player* player);
	void checkCollisionWithAir();
	void markChunkChanged(ChunkPos pos, int x, int z);
	void loadModels();
	void unloadModels();

	bool firstLoad = true;
	ChunkPos hashCoord(Vector3 toHash);
	ChunkNumber chunkNumber = CHUNK_30;
	std::vector<ChunkPos> chunkPointsToLoad;
	std::unordered_map<ChunkPos, Chunk, ChunkPosHash> map;
private:
	BlockModels blockModels;
	Material meshMaterial;
	FastNoiseLite terrainNoise = FastNoiseLite(1337);
	FastNoiseLite mountainNoise = FastNoiseLite(23222);
};

void DrawBlock(BoundingBox box, Color color);
void blockCoordToIndex(Vector3 ret);
