#include "camera.hpp"
#include "raylib.h"
#include "raymath.h"
#include <vector>

PlayerCamera::PlayerCamera(Vector3 target){
	distance = 1;
	height = 70.0f;
	yaw = 0.0f;
	pitch = 30.0f;
	sensitivity = 0.13f; //faz o l
	direction = { 0 };
	
	camera.position = Vector3Add(
        target,
        {0, height, distance }
    );
	target.x += 5;
	target.z += 5;

	camera.target = target;
	camera.up = { 0, 1, 0 };
	camera.fovy = 60.0f;
	camera.projection = CAMERA_PERSPECTIVE;
}
void PlayerCamera::update(Vector3 target) {
	Vector2 mouse = GetMouseDelta();
	target.y += 25;
	yaw -= mouse.x * sensitivity;
	pitch += mouse.y * sensitivity;

	if (pitch > 90) pitch = 89.99;
	if (pitch < -90) pitch = -89.99;

	float yawRad = yaw * DEG2RAD;
	float pitchRad = pitch * DEG2RAD;
	Vector3 offset;
	height = height;
	offset.x = cosf(pitchRad)* sinf(yawRad) * distance;
	offset.y = sinf(pitchRad) *distance;
	offset.z = cosf(pitchRad)*cosf(yawRad)* distance;

	camera.position = Vector3Add(target, offset);
	direction = Vector3Normalize(Vector3Subtract(target, camera.position));
	camera.target = target;
}