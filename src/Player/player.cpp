#include "player.hpp"
#include "camera.hpp"
#include <cmath>

//Construtor da classe
Player::Player(Vector3 startPosition) {
	position = startPosition;
	hitbox.min = { position.x - 6, position.y, position.z - 6 };
	hitbox.max = { position.x + 6, position.y+30, position.z + 6 };

	hp = 100.0f;
	speed = 7.9f;
	damage = 10.0f;
	lastChunk.x;
	lastChunk.z;
	
	inGround = false;
	active = true;
}
void Player::draw() {
	if (cameraDist) {
		DrawBoundingBox(hitbox, BLACK);
	}

	Vector3 rotationAxis = { -1.0f, 0.0f, 0.0f };
}

void Player::update(PlayerCamera *camera) {
	Vector3 direction = camera->getDirection();
	if (IsKeyDown(KEY_W)) {
		position.x = position.x + direction.x * speed;
		position.z = position.z + direction.z * speed;
	}
	if (IsKeyDown(KEY_S)) {
		position.x = position.x - direction.x * speed;
		position.z = position.z - direction.z * speed;
	}
	if (IsKeyDown(KEY_LEFT_CONTROL)) {
		position.y -= speed;
	}
	if (IsKeyDown(KEY_SPACE)) {
		position.y += speed;
		inGround = false;
	}
	if (IsKeyDown(KEY_A) || IsKeyDown(KEY_D)) {
		Vector3 up = { 0.0f, 1.0f, 0.0f };
		Vector3 right = Vector3Normalize(Vector3CrossProduct(direction, up));
		if (IsKeyDown(KEY_A)) {
			position.x = position.x - right.x * speed;
			position.z = position.z - right.z * speed;
		}
		if (IsKeyDown(KEY_D)) {
			position.x = position.x + right.x * speed;
			position.z = position.z + right.z * speed;
		}
	}
	if (IsKeyReleased(KEY_F5)) {
		if (cameraDist) cameraDist = 0;
		else cameraDist = 1;

		camera->setDistanceCamera(cameraDist);
	}


	hitbox.min = { position.x - 6, position.y, position.z - 6 };
	hitbox.max = { position.x + 6, position.y+30, position.z + 6 };
}
void Player::gravity(float* verticalSpeed, World* world) {
	if (!inGround) {
		position.y -= *verticalSpeed;
		if(*verticalSpeed<2.4f) *verticalSpeed += 0.02f;
	}
	else *verticalSpeed = 0;
	inGround = false;
	int blockXMin = (int)floorf((position.x - 6) / 16.0f);
	int blockXMax = (int)floorf((position.x + 6) / 16.0f);
	int blockZMin = (int)floorf((position.z - 6) / 16.0f);
	int blockZMax = (int)floorf((position.z + 6) / 16.0f);
	int blockY = (int)floorf(position.y / 16.0f);
	for (int x = blockXMin; x <= blockXMax; x++) {
		for (int z = blockZMin; z <= blockZMax; z++) {
			for (int y = blockY - 1; y <= blockY; y++) {
				ChunkPos pos = world->hashCoord({ (float)x * 16, 0, (float)z * 16 });
				auto temp = world->map.find(pos);
				if (temp == world->map.end() || y < 0 || y >= CHUNK_Y_LENGTH) continue;
				int localX = x - pos.x * 16;
				int localZ = z - pos.z * 16;
				int index = localX + localZ * 16 + y * 256;
				Block& block = temp->second.blocks[index];
				if (block.type != AIR && block.boxSet && CheckCollisionBoxes(hitbox, block.box) && position.y <= block.box.max.y + 4) {
					inGround = true;
					position.y = block.box.max.y;
					*verticalSpeed = 0;
				}
			}
		}
	}
	hitbox.min = { position.x - 6, position.y, position.z - 6 };
	hitbox.max = { position.x + 6, position.y + 30, position.z + 6 };
}
void Player::rayLineInteract(World* world, PlayerCamera* camera) {
	rayLine.direction = camera->getDirection();
	Camera3D cam = camera->getCamera();
	rayLine.position = cam.position;

	hitBoxIndex = -1;
	coll = { 0 };
	int rayDistanceMaxL = rayDistanceMax;

	Vector3 previousPosition = rayLine.position;
	for (int i = 0; i < rayDistanceMaxL * 2; i++) {
		previousPosition = rayLine.position;
		rayLine.position += Vector3Scale(rayLine.direction, 0.5f);

		ChunkPos temp = world->hashCoord(rayLine.position);

		if (world->map.find(temp) == world->map.end()) continue;

		Chunk& chunk = world->map.at(temp);

		// Coordenadas locais do bloco
		int x = (int)floor(rayLine.position.x / 16.0f) - temp.x * 16;
		int y = (int)floor(rayLine.position.y / 16.0f);
		int z = (int)floor(rayLine.position.z / 16.0f) - temp.z * 16;

		if (x < 0 || x >= 16 || y < 0 || y >= CHUNK_Y_LENGTH || z < 0 || z >= 16) continue;

		int index = x + z * 16 + y * 256;

		if (chunk.blocks[index].type == AIR) continue;

		hitBoxIndex = index;

		coll.hit = true;
		coll.distance = (i + 1) * 0.5f;
		coll.point = rayLine.position;

		if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
			chunk.blocks[hitBoxIndex].type = AIR;
			world->markChunkChanged(temp, x, z);
		}
		else if (IsMouseButtonPressed(MOUSE_BUTTON_RIGHT)) {
			ChunkPos placeChunkPos = world->hashCoord(previousPosition);
			auto placeChunk = world->map.find(placeChunkPos);
			int px = (int)floor(previousPosition.x / 16.0f) - placeChunkPos.x * 16;
			int py = (int)floor(previousPosition.y / 16.0f);
			int pz = (int)floor(previousPosition.z / 16.0f) - placeChunkPos.z * 16;
			if (placeChunk != world->map.end() && px >= 0 && px < 16 && py >= 0 && py < CHUNK_Y_LENGTH && pz >= 0 && pz < 16) {
				int placeIndex = px + pz * 16 + py * 256;
				Block& placeBlock = placeChunk->second.blocks[placeIndex];
				if (!placeBlock.boxSet) {
					placeBlock.box.min = { (float)(placeChunkPos.x * 256 + px * 16), (float)(py * 16), (float)(placeChunkPos.z * 256 + pz * 16) };
					placeBlock.box.max = { placeBlock.box.min.x + 16, placeBlock.box.min.y + 16, placeBlock.box.min.z + 16 };
					placeBlock.boxSet = true;
				}
				if (placeBlock.type == AIR && !CheckCollisionBoxes(hitbox, placeBlock.box)) {
					placeBlock.type = STONE;
					world->markChunkChanged(placeChunkPos, px, pz);
				}
			}
		}

		break;
	}
}
