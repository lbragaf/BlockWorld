#include "world.hpp"
#include "Player/player.hpp"
#include <cmath>
#include <cstring>
#include <vector>

ChunkPos World::hashCoord(Vector3 toHash) {
	ChunkPos ret;
	ret.x = (int)std::floor(toHash.x / 256);
	ret.z = (int)std::floor(toHash.z / 256);
	return ret;
}
void World::loadModels(){
	meshMaterial = LoadMaterialDefault();
	terrainNoise.SetNoiseType(FastNoiseLite::NoiseType_Perlin);
	terrainNoise.SetFrequency(0.006f);
	terrainNoise.SetFractalType(FastNoiseLite::FractalType_FBm);
	terrainNoise.SetFractalOctaves(4);
	terrainNoise.SetFractalGain(0.5f);
	mountainNoise.SetNoiseType(FastNoiseLite::NoiseType_Perlin);
	mountainNoise.SetFrequency(0.0025f);
	blockModels.grass = LoadModel("assets/models/grass.gltf");
	blockModels.dirt = LoadModel("assets/models/dirt.gltf");
	blockModels.dirtWithGrass = LoadModel("assets/models/dirt_with_grass.gltf");
	blockModels.stone = LoadModel("assets/models/stone.gltf");
	blockModels.lava = LoadModel("assets/models/lava.gltf");
}
void World::unloadModels() {
	for (auto& [pos, chunk] : map) {
		if (chunk.mesh.vertexCount > 0) UnloadMesh(chunk.mesh);
	}
	UnloadMaterial(meshMaterial);
	UnloadModel(blockModels.grass);
	UnloadModel(blockModels.dirt);
	UnloadModel(blockModels.dirtWithGrass);
	UnloadModel(blockModels.stone);
	UnloadModel(blockModels.lava);
}

void World::generateChunk(ChunkPos chunkPos) {
	//Verifica se chunkPos já foi carregado e pertence ao vetor dinamico
	//caso não pertença -> map.end()
	if (map.find(chunkPos) == map.end()) {

		Chunk chunkk;

		map.emplace(chunkPos, chunkk);
		
		///////////
		Chunk& chunk = map.at(chunkPos);

		chunk.chunkBox.min.x = chunkPos.x * 256;
		chunk.chunkBox.min.z = chunkPos.z * 256;
		chunk.chunkBox.min.y = 0;

		chunk.chunkBox.max.x = chunk.chunkBox.min.x + 256;
		chunk.chunkBox.max.z = chunk.chunkBox.min.z + 256;
		chunk.chunkBox.max.y = CHUNK_Y_LENGTH*16;
		
		for (int x = 0; x < CHUNK_X_LENGTH; x++) {
			for (int z = 0; z < CHUNK_Z_LENGTH; z++) {
				int worldX = chunkPos.x * CHUNK_X_LENGTH + x;
				int worldZ = chunkPos.z * CHUNK_Z_LENGTH + z;
				float base = (terrainNoise.GetNoise((float)worldX, (float)worldZ) + 1.0f) * 0.5f;
				float mountain = (mountainNoise.GetNoise((float)worldX, (float)worldZ) + 1.0f) * 0.5f;
				float plainsHeight = 5.0f + base * 48.0f;
				float mountainHeight = 70.0f + base * 10.0f;
				float mountainBlend = (mountain - 0.48f) / (0.78f - 0.48f);
				if (mountainBlend < 0.0f) mountainBlend = 0.0f;
				if (mountainBlend > 1.0f) mountainBlend = 1.0f;
				mountainBlend = mountainBlend * mountainBlend * (3.0f - 2.0f * mountainBlend);
				int height = (int)(plainsHeight + (mountainHeight - plainsHeight) * mountainBlend);
				if (height >= CHUNK_Y_LENGTH) height = CHUNK_Y_LENGTH - 1;

				for (int y = 0; y <= height; y++) {
					int index = x + z * CHUNK_X_LENGTH + y * CHUNK_X_LENGTH * CHUNK_Z_LENGTH;
					Block& block = chunk.blocks[index];
					block.type = y == 0 ? BEDROCK : (y == height ? GRASS : STONE);
					block.box.min = { (float)worldX * 16, (float)y * 16, (float)worldZ * 16 };
					block.box.max = { block.box.min.x + 16, block.box.min.y + 16, block.box.min.z + 16 };
					block.boxSet = true;
				}
		}
		}
		chunk.dirty = true;
		for (int x = -1; x <= 1; x += 2) {
			ChunkPos neighborPos = { chunkPos.x + x, chunkPos.z };
			auto neighbor = map.find(neighborPos);
			if (neighbor != map.end()) neighbor->second.dirty = true;
			neighborPos = { chunkPos.x, chunkPos.z + x };
			neighbor = map.find(neighborPos);
			if (neighbor != map.end()) neighbor->second.dirty = true;
		}
	}
}
void World::drawTest(Player* player) {
	for (ChunkPos pos : chunkPointsToLoad) {
		auto chunk = map.find(pos);
		if (chunk == map.end()) continue;
		float minX = (float)pos.x * 256.0f;
		float minZ = (float)pos.z * 256.0f;
		float playerX = player->getPosition().x;
		float playerZ = player->getPosition().z;
		float dx = playerX < minX ? minX - playerX : (playerX > minX + 256 ? playerX - minX - 256 : 0);
		float dz = playerZ < minZ ? minZ - playerZ : (playerZ > minZ + 256 ? playerZ - minZ - 256 : 0);
		if (dx * dx + dz * dz > 90*90 *0) {
			if (chunk->second.mesh.vertexCount > 0) DrawMesh(chunk->second.mesh, meshMaterial, MatrixIdentity());
			continue;
		}
		for (int i : chunk->second.visibleBlocks) {
			Block& block = chunk->second.blocks[i];
			switch (block.type) {
				case BEDROCK:
					DrawModel(blockModels.lava,
					{block.box.min.x + 8, block.box.min.y + 8, block.box.min.z + 8},
					10.0f,
					WHITE
					);
					break;
				case STONE:
					DrawModel(blockModels.stone,
					{block.box.min.x + 8, block.box.min.y + 8, block.box.min.z + 8},
					10.0f,
					WHITE
					);
					break;
				case GRASS:
					DrawModel(blockModels.dirtWithGrass,
					{block.box.min.x + 8, block.box.min.y + 8, block.box.min.z + 8},
					8.0f,
					WHITE
					);
					break;
				case AIR: break;
			}
		}
		DrawBoundingBox(chunk->second.chunkBox, RED);
	}
}
void World::needLoadChunk(Player* player, ChunkPos temp) {
	if (map.find(temp) == map.end()) {
		generateChunk(temp);
	}
}

void World::markChunkChanged(ChunkPos pos, int x, int z) {
	auto chunk = map.find(pos);
	if (chunk != map.end()) chunk->second.dirty = true;
	if (x == 0) {
		auto neighbor = map.find({ pos.x - 1, pos.z });
		if (neighbor != map.end()) neighbor->second.dirty = true;
	}
	if (x == 15) {
		auto neighbor = map.find({ pos.x + 1, pos.z });
		if (neighbor != map.end()) neighbor->second.dirty = true;
	}
	if (z == 0) {
		auto neighbor = map.find({ pos.x, pos.z - 1 });
		if (neighbor != map.end()) neighbor->second.dirty = true;
	}
	if (z == 15) {
		auto neighbor = map.find({ pos.x, pos.z + 1 });
		if (neighbor != map.end()) neighbor->second.dirty = true;
	}
}

void World::callChunkFunctions(Player* player) {
	ChunkPos actual = hashCoord(player->getPosition());
	player->actual = actual;

	if (actual == player->lastChunk &&!firstLoad) return;

	firstLoad = false;
	player->lastChunk = actual;

	//static_cast transforma o enum em um inteiro
	int radius = static_cast<int>(chunkNumber);

	//Limpa o vetor dinamico para adicionar os chunk atuais
	chunkPointsToLoad.clear();
	//for para adicionar no vetor as chunks ao redor
	for (int x = -radius; x <= radius; x++) {
		for (int z = -radius; z <= radius; z++) {
			ChunkPos temp;
			temp.x = actual.x + x;
			temp.z = actual.z + z;

			chunkPointsToLoad.emplace_back(temp);
		}
	}
	//Depois de carregado as chunks no vetor, joga na função pra ver se precisa
	//criar ela ou não
	for (int i = 0; i < chunkPointsToLoad.size(); i++) {
		//ChunkPos temp = hashCoord(chunkPointsToLoad[i]);
		needLoadChunk(player, chunkPointsToLoad[i]);
	}
}
void World::checkCollisionWithAir() {
	for (ChunkPos pos : chunkPointsToLoad) {
		auto chunkIt = map.find(pos);
		if (chunkIt == map.end() || !chunkIt->second.dirty) continue;
		Chunk& chunk = chunkIt->second;
		chunk.visibleBlocks.clear();
		std::vector<float> vertices;
		std::vector<float> normals;
		std::vector<unsigned char> colors;
		std::vector<unsigned short> indices;
		Vector3 facePoints[6][4] = {
			{{0,16,0},{0,16,16},{16,16,16},{16,16,0}}, {{0,0,0},{16,0,0},{16,0,16},{0,0,16}},
			{{0,0,16},{16,0,16},{16,16,16},{0,16,16}}, {{0,0,0},{0,16,0},{16,16,0},{16,0,0}},
			{{16,0,0},{16,16,0},{16,16,16},{16,0,16}}, {{0,0,0},{0,0,16},{0,16,16},{0,16,0}}
		};
		Vector3 faceNormals[6] = { {0,1,0}, {0,-1,0}, {0,0,1}, {0,0,-1}, {1,0,0}, {-1,0,0} };
		int faceX[6] = { 0, 0, 0, 0, 1, -1 };
		int faceY[6] = { 1, -1, 0, 0, 0, 0 };
		int faceZ[6] = { 0, 0, 1, -1, 0, 0 };
		for (int i = 0; i < chunk.blocks.size(); i++) {
			Block& block = chunk.blocks[i];
			block.draw = false;
			if (block.type == AIR) continue;
			int x = i % 16;
			int z = (i / 16) % 16;
			int y = i / 256;
			Color color = block.type == GRASS ? Color{ 75, 165, 75, 255 } : (block.type == BEDROCK ? Color{ 70, 70, 70, 255 } : Color{ 135, 135, 135, 255 });
			for (int side = 0; side < 6; side++) {
				int nx = x + faceX[side], ny = y + faceY[side], nz = z + faceZ[side];
				ChunkPos neighborPos = pos;
				if (nx < 0) { nx = 15; neighborPos.x--; }
				if (nx > 15) { nx = 0; neighborPos.x++; }
				if (nz < 0) { nz = 15; neighborPos.z--; }
				if (nz > 15) { nz = 0; neighborPos.z++; }
				bool exposed = ny < 0 || ny >= CHUNK_Y_LENGTH;
				if (!exposed) {
					auto neighbor = map.find(neighborPos);
					if (neighbor == map.end()) exposed = true;
					else {
						int neighborIndex = nx + nz * 16 + ny * 256;
						exposed = neighbor->second.blocks[neighborIndex].type == AIR;
					}
				}
				if (!exposed || vertices.size() / 3 > 65531) continue;
				block.draw = true;
				unsigned short start = (unsigned short)(vertices.size() / 3);
				float shade = side == 0 ? 1.0f : (side == 1 ? 0.5f : (side < 4 ? 0.75f : 0.85f));
				for (int corner = 0; corner < 4; corner++) {
					Vector3 point = Vector3Add(block.box.min, facePoints[side][corner]);
					vertices.insert(vertices.end(), { point.x, point.y, point.z });
					normals.insert(normals.end(), { faceNormals[side].x, faceNormals[side].y, faceNormals[side].z });
					colors.insert(colors.end(), { (unsigned char)(color.r * shade), (unsigned char)(color.g * shade), (unsigned char)(color.b * shade), color.a });
				}
				indices.insert(indices.end(), { start, (unsigned short)(start + 1), (unsigned short)(start + 2), start, (unsigned short)(start + 2), (unsigned short)(start + 3) });
			}
			if (block.draw) chunk.visibleBlocks.push_back(i);
		}
		if (chunk.mesh.vertexCount > 0) UnloadMesh(chunk.mesh);
		chunk.mesh = { 0 };
		if (!vertices.empty()) {
			chunk.mesh.vertexCount = (int)(vertices.size() / 3);
			chunk.mesh.triangleCount = (int)(indices.size() / 3);
			chunk.mesh.vertices = (float*)MemAlloc(vertices.size() * sizeof(float));
			chunk.mesh.normals = (float*)MemAlloc(normals.size() * sizeof(float));
			chunk.mesh.colors = (unsigned char*)MemAlloc(colors.size() * sizeof(unsigned char));
			chunk.mesh.indices = (unsigned short*)MemAlloc(indices.size() * sizeof(unsigned short));
			std::memcpy(chunk.mesh.vertices, vertices.data(), vertices.size() * sizeof(float));
			std::memcpy(chunk.mesh.normals, normals.data(), normals.size() * sizeof(float));
			std::memcpy(chunk.mesh.colors, colors.data(), colors.size() * sizeof(unsigned char));
			std::memcpy(chunk.mesh.indices, indices.data(), indices.size() * sizeof(unsigned short));
			UploadMesh(&chunk.mesh, false);
		}
		chunk.dirty = false;
	}
}
void DrawBlock(BoundingBox box, Color color) {
	Vector3 size = Vector3Subtract(box.max, box.min);
	Vector3 center = Vector3Scale(Vector3Add(box.min, box.max), 0.5f);

	DrawCubeV(center, size, color);
}
