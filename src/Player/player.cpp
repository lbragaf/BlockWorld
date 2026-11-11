#include "player.hpp"
#include "camera.hpp"

//Construtor da classe
Player::Player(Vector3 startPosition) {
	position = startPosition;
	hitbox.min = { position.x - 5, position.y, position.z - 5 };
	hitbox.max = { position.x + 5, position.y+16, position.z + 5 };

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
	//DrawCube(position, 5, 10, 5, GREEN);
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

	hitbox.min = { position.x - 2.5f, position.y, position.z - 2.5f };
	hitbox.max = { position.x + 5, position.y + 10, position.z + 5 };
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
	rayLine.position = cam.target;
	if (world->map.find(actual) != world->map.end()) {
		Chunk& chunk = world->map.at(actual);
		coll = { 0 };

		hitBoxIndex = -1;
		
		for (int i = 0; i < chunk.blocks.size();i++) {
			if (!chunk.blocks[i].draw||chunk.blocks[i].type == AIR) continue;

			RayCollision temp = GetRayCollisionBox(rayLine, chunk.blocks[i].box);
			
			if (temp.hit && (!coll.hit || temp.distance < coll.distance)) {
				coll = temp;
				hitBoxIndex = i;
			}
		}
		if (coll.hit && coll.distance < 40&&hitBoxIndex!=-1/*2 bloco e meio*/) {
			//Tirar bloco
			if (IsMouseButtonReleased(MOUSE_BUTTON_LEFT)) {
				chunk.blocks[hitBoxIndex].type = AIR;
				chunk.dirty = true;
			}
			//Colocar bloco
			if (IsMouseButtonPressed(MOUSE_BUTTON_RIGHT)) {
				//Cima e baixo
				if (hitBoxIndex += 256 < chunk.blocks.size()) if (coll.normal.x == 0 && coll.normal.y == 1 && coll.normal.z == 0) hitBoxIndex += 256;
				if (hitBoxIndex -= 256>0) if (coll.normal.x == 0 && coll.normal.y == -1 && coll.normal.z == 1) hitBoxIndex -= 256;
				//Lados z
				if (hitBoxIndex += 16 < chunk.blocks.size()) if (coll.normal.x == 0 && coll.normal.y == 0 && coll.normal.z == 1); hitBoxIndex += 16;
				if (hitBoxIndex -= 16>0) if (coll.normal.x == 0 && coll.normal.y == 0 && coll.normal.z == -1); hitBoxIndex -= 16;
				//Lados x
				if (hitBoxIndex += 1 < chunk.blocks.size()) if (coll.normal.x == 1 && coll.normal.y == 0 && coll.normal.z == 0); hitBoxIndex += 1;
				if(hitBoxIndex -= 1>0) if (coll.normal.x == -1 && coll.normal.y == 0 && coll.normal.z == 0); hitBoxIndex -= 1;

				chunk.blocks[hitBoxIndex].type = STONE;
				chunk.dirty = true;
			}
		}
	}

}