#pragma once

typedef struct 
{
	bool active;
	float x;
	float y;
	float z;
	Texture2D sprite;
}PB2Object;

PB2Object CreateObject(float x, float y, float z, Texture2D sprite);
void DrawObject(PB2Object* object, PB2Camera* camera);
int ObjectDistanceToCamera(PB2Object* object, PB2Camera* camera);