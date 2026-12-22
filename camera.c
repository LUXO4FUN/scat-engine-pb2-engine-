#include "raylib.h"
#include "raymath.h"
#include "defs.h"
#include "camera.h"
#include "object.h"

void MoveCamera(PB2Camera* camera)
{
	if (IsKeyDown(KEY_RIGHT))
	{
		camera->yDirection += GetFrameTime() * 250.0;
	}
	if (IsKeyDown(KEY_LEFT))
	{
		camera->yDirection -= GetFrameTime() * 250.0;
	}
	if (IsKeyDown(KEY_UP))
	{
		camera->xDirection += GetFrameTime() * 250.0;
		if (camera->xDirection > 50)
		{
			camera->xDirection = 50;
		}
	}
	if (IsKeyDown(KEY_DOWN))
	{
		camera->xDirection -= GetFrameTime() * 250.0;
		if (camera->xDirection < -50)
		{
			camera->xDirection = -50;
		}
	}
	if (IsKeyDown(KEY_W))
	{
		camera->x += GetFrameTime() * 250.0 * sinf(camera->yDirection * DEG2RAD);
		camera->z += GetFrameTime() * 250.0 * cosf(camera->yDirection * DEG2RAD);
	}
	if (IsKeyDown(KEY_S))
	{
		camera->x -= GetFrameTime() * 250.0 * sinf(camera->yDirection * DEG2RAD);
		camera->z -= GetFrameTime() * 250.0 * cosf(camera->yDirection * DEG2RAD);
	}
	if (IsKeyDown(KEY_D))
	{
		camera->x += GetFrameTime() * 250.0 * cosf(camera->yDirection * DEG2RAD);
		camera->z -= GetFrameTime() * 250.0 * sinf(camera->yDirection * DEG2RAD);
	}
	if (IsKeyDown(KEY_A))
	{
		camera->x -= GetFrameTime() * 250.0 * cosf(camera->yDirection * DEG2RAD);
		camera->z += GetFrameTime() * 250.0 * sinf(camera->yDirection * DEG2RAD);
	}
}