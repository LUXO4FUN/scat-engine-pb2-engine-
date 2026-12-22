#include "raylib.h"
#include "raymath.h"
#include "defs.h"
#include "camera.h"
#include "object.h"

void DrawHorizon(Texture2D horizon, PB2Camera* camera)
{
	DrawTexture(horizon, 0, -360 + camera->xDirection * 6.0, WHITE);
}