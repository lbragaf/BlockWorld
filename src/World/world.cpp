#include "world.hpp"
#include "Player/player.hpp"
#include <cmath>

ChunkPos World::hashCoord(Vector3 toHash) {
	ChunkPos ret;
	ret.x = (int)std::floor(toHash.x / 256);
	ret.z = (int)std::floor(toHash.z / 256);
	return ret;
}
void World::loadModels(){
	blockModels.grass = LoadModel("assets/models/grass.gltf");
	blockModels.dirt = LoadModel("assets/models/dirt.gltf");
	blockModels.dirtWithGrass = LoadModel("assets/models/dirt_with_grass.gltf");
	blockModels.stone = LoadModel("assets/models/stone.gltf");
	blockModels.lava = LoadModel("assets/models/lava.gltf");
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
		
		//Declarando as primeiras camadas de forma manual (sem noise)
		for (int i = 0; i < 256; i++) {
			chunk.blocks[i].type = BEDROCK;
		}
		for (int i = 256; i < 768; i++) {
			chunk.blocks[i].type = STONE;
		}
		for (int i = 768; i < 1024; i++) {
			chunk.blocks[i].type = GRASS;
		}
	}
}
void World::drawTest(Player* player) {
	int qtdChunk = 0;

	for (auto& [first, second] : map) {
		qtdChunk++;
		
		//Isso tá errado pois se uma chunk estiver "dirty", isso vai passar
		//verificando todas, corrigir isso depois
		if (second.dirty) {
			checkCollisionWithAir();
			second.dirty = false;
		}

		bool test = false;
		//printf("\nChunks: ");
		for (int i = 0; i < chunkPointsToLoad.size();i++) {
			//printf(" (%d, %d)", chunkPointsToLoad[i].x, chunkPointsToLoad[i].z);
			if (test) break;
			if (first == chunkPointsToLoad[i]) {
				test = true;
			}
			else test = false;
		}
		if (!test) continue;

		int x, y, z, remain;
		for (int i = 0; i < second.blocks.size(); i++) {
			y = i / 256;
			remain = i % 256;
			z = remain / 16;
			x = remain % 16;

			//Definir a forma da chunk de maneira mais ampla
			if (!second.blocks[i].boxSet) {
				second.blocks[i].box.min = {
						((float)first.x * 256) + x * 16, //ou ((xC * 16) + x) * 16
						(float)y * 16,
						((float)first.z * 256) + z * 16 };
				second.blocks[i].box.max = {
					(((float)first.x * 256) + x * 16) + 16, //ou ((xC * 16) + x) * 16
					((float)y * 16) + 16,
					(((float)first.z * 256) + z * 16) + 16
				};
				second.blocks[i].boxSet = true;
				second.dirty = true;
			}

			if (second.blocks[i].draw) {
				switch (second.blocks[i].type) {
				case BEDROCK:
					// DrawBlock(second.blocks[i].box, Fade(BLACK, 0.8f));
					// DrawBoundingBox(second.blocks[i].box, RED);

					DrawModel(blockModels.lava, 
					(Vector3) {second.blocks[i].box.min.x+8, second.blocks[i].box.min.y + 8, second.blocks[i].box.min.z +8},
					10.0f,
					WHITE
					);
					break;
				case STONE:
					// DrawBlock(second.blocks[i].box, Fade(DARKGRAY, 0.8f));
					// DrawBoundingBox(second.blocks[i].box, GREEN);

					DrawModel(blockModels.stone, 
					(Vector3) {second.blocks[i].box.min.x+8, second.blocks[i].box.min.y + 8, second.blocks[i].box.min.z +8},
					10.0f,
					WHITE
					);
					break;
				case GRASS:
					// DrawBlock(second.blocks[i].box, Fade(GREEN, 1));
					// DrawBoundingBox(second.blocks[i].box, GRAY);

					DrawModel(blockModels.dirtWithGrass, 
					(Vector3) {second.blocks[i].box.min.x+8, second.blocks[i].box.min.y + 8, second.blocks[i].box.min.z +8},
					8.0f,
					WHITE
					);

					break;
				case AIR:
					DrawBoundingBox(second.blocks[i].box, Fade(WHITE, 0.1f));
					break;
				}
			}
		}

		DrawBoundingBox(second.chunkBox, RED);

	}
	//printf("\nQTD Chunk: %d\n", qtdChunk);
}
void World::needLoadChunk(Player* player, ChunkPos temp) {
	if (map.find(temp) == map.end()) {
		generateChunk(temp);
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
	for (auto& [first, second] : map) {
		bool test = false;
		for (int i = 0; i < chunkPointsToLoad.size();i++) {
			if (test) break;
			if (first == chunkPointsToLoad[i]) {
				test = true;
			}
			else test = false;
		}
		if (!test) continue;

		for (int i = 0; i < second.blocks.size();i++) {
			second.blocks[i].draw = false;

			//Verificando se um dos lados é AIR
			if (second.blocks[i].type != AIR) {
				if (i + 256 < second.blocks.size()) {
					if (second.blocks[i + 256].type == AIR) second.blocks[i].draw = true;
				}
				if (i - 256 > 0) {
					if (second.blocks[i - 256].type == AIR) second.blocks[i].draw = true;
				}
				if (i + 16 < second.blocks.size()) {
					if (second.blocks[i + 16].type == AIR) second.blocks[i].draw = true;
				}
				if (i - 16>0) {
					if (second.blocks[i - 16].type == AIR) second.blocks[i].draw = true;
				}
				if (i + 1 < second.blocks.size()) {
					if (second.blocks[i + 1].type == AIR) second.blocks[i].draw = true;
				}
				if (i - 1>0) {
					if (second.blocks[i - 1].type == AIR) second.blocks[i].draw = true;
				}
			}
		}
	}
}
void DrawBlock(BoundingBox box, Color color) {
	Vector3 size = Vector3Subtract(box.max, box.min);
	Vector3 center = Vector3Scale(Vector3Add(box.min, box.max), 0.5f);

	DrawCubeV(center, size, color);
}