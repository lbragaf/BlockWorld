#pragma once
#include "raylib.h"

class PlayerCamera {
public:
	PlayerCamera(Vector3 target);

	void update(Vector3 target);

	Camera3D getCamera() const { return camera; };
	Vector3 getDirection() const { return direction; };
	void setDistanceCamera(int x) { if (x) distance = 60; else distance = 1; };
private:

	Camera3D camera;

	float distance;
	float height;
	Vector3 direction;
	float yaw;
	float pitch;

	float sensitivity;
};