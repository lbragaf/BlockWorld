#include "player.hpp"
#include "camera.hpp"

//Construtor da classe
Player::Player(Vector3 startPosition) {
	position = startPosition;
	hitbox.min = { position.x - 6, position.y, position.z - 6 };
	hitbox.max = { position.x + 6, position.y+30, position.z + 6 };

	hp = 100.0f;
	speed = 0.9f;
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
	ChunkPos pos = world->hashCoord(position);

	int x, y, z, remain;
	auto temp = world->map.find(pos);
	if (temp == world->map.end()) {
		inGround = false;
		return;
	}

	inGround = false;
	for (int i = 0; i < temp->second.blocks.size();i++) {
		if (temp->second.blocks[i].type == AIR) continue;
		y = i / 256;
		remain = i % 256;
		z = remain / 16;
		x = remain % 16;
		if (CheckCollisionBoxes(hitbox, temp->second.blocks[i].box)) {
			inGround = true;
			position.y = temp->second.blocks[i].box.max.y;
		}
	}
}
void Player::rayLineInteract(World* world, PlayerCamera* camera) {
	rayLine.direction = camera->getDirection();
	Camera3D cam = camera->getCamera();
	rayLine.position = cam.position;

	hitBoxIndex = -1;
	coll = { 0 };
	rayDistanceMax = 40;

	for (int i = 0; i < rayDistanceMax; i++) {
		rayLine.position += rayLine.direction;

		ChunkPos temp = world->hashCoord(rayLine.position);

		if (world->map.find(temp) == world->map.end()) continue;

		Chunk& chunk = world->map.at(temp);

		// Coordenadas locais do bloco
		int x = (int)floor(rayLine.position.x / 16.0f) - temp.x * 16;
		int y = (int)floor(rayLine.position.y / 16.0f);
		int z = (int)floor(rayLine.position.z / 16.0f) - temp.z * 16;

		if (x < 0 || x >= 16 || y < 0 || y >= 16 || z < 0 || z >= 16) continue;

		int index = x + z * 16 + y * 256;

		if (chunk.blocks[index].type == AIR) continue;

		hitBoxIndex = index;

		coll.hit = true;
		coll.distance = i + 1;
		coll.point = rayLine.position;

		if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
			chunk.blocks[hitBoxIndex].type = AIR;
			chunk.dirty = true;
		}
		else if (IsMouseButtonPressed(MOUSE_BUTTON_RIGHT)) {
			// Colocar bloco posteriormente.
		}

		break;
	}
}