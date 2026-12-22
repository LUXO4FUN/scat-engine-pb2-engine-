#pragma once

typedef struct
{
	float x;
	float y;
	float z;
	float xDirection;
	float yDirection;
}PB2Camera;

void MoveCamera(PB2Camera* camera);