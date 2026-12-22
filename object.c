#include "raylib.h"
#include "raymath.h"
#include "defs.h"
#include "camera.h"
#include "object.h"

PB2Object CreateObject(float x, float y, float z, Texture2D sprite)
{
	PB2Object temp;
	temp.active = true;
	temp.x = x;
	temp.y = y;
	temp.z = z;
	temp.sprite = sprite;
	return temp;
}

void DrawObject(PB2Object* object, PB2Camera* camera)
{
	float x = object->x - camera->x;
	float y = object->y - camera->y;
	float z = object->z - camera->z;
	float xDirection = (camera->xDirection);
	float yDirection = -(camera->yDirection);

	float rotatedX = (z * sinf(yDirection * DEG2RAD)) + (x * cosf(yDirection * DEG2RAD));
	float rotatedZ = (z * cosf(yDirection * DEG2RAD)) - (x * sinf(yDirection * DEG2RAD));
	float rotatedY = (rotatedZ * sinf(xDirection * DEG2RAD)) + (y * cosf(xDirection * DEG2RAD));
	float rotatedZ2 = (rotatedZ * cosf(xDirection * DEG2RAD)) - (y * sinf(xDirection * DEG2RAD));
	Vector2 pos = { ((rotatedX - (object->sprite.width / 2.0)) * (DIST_TO_SCREEN / rotatedZ2)) + GetScreenWidth() / 2.0, ((rotatedY - (object->sprite.height / 2.0)) * (DIST_TO_SCREEN / rotatedZ2)) + GetScreenHeight() / 2.0};
	if (rotatedZ2 > 30)
	{
		//DrawTextureEx(object->sprite, pos, -atan2f((pos.x - GetScreenWidth() / 2.0f) * sinf(xDirection * DEG2RAD), DIST_TO_SCREEN) * RAD2DEG, (DIST_TO_SCREEN / rotatedZ2), WHITE);
		DrawTextureEx(object->sprite, pos, 0, (DIST_TO_SCREEN / rotatedZ2), WHITE);
	}
}

int ObjectDistanceToCamera(PB2Object* object, PB2Camera* camera)
{
	return ((object->x - camera->x) * (object->x - camera->x)) + ((object->y - camera->y) * (object->y - camera->y)) + ((object->z - camera->z) * (object->z - camera->z));
}