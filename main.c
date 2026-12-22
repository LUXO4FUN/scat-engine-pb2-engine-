#include <stdio.h>
#include <stdlib.h>
#include "raylib.h"
#include "raymath.h"
#include "defs.h"
#include "camera.h"
#include "object.h"
#include "horizon.h"

PB2Camera camera = { 0, 0, 0, 0, 0 };
PB2Object objects[MAX_OBJECTS] = { 0 };
PB2Object objectDrawOrder[MAX_OBJECTS] = { 0 };

void SortDrawOrder(PB2Object a[], int n, PB2Camera* camera);
void AddObject(float x, float y, float z, Texture2D sprite);
PB2Object AddTower(float x, float y, Texture2D sprite);

int main()
{
	const int screenWidth = 960;
	const int screenHeight = 720;

	InitWindow(screenWidth, screenHeight, "pb2");
	SetTargetFPS(60);

	Image icon = LoadImage("assets/funi.png");

	SetWindowIcon(icon);

	Texture2D tymon1 = LoadTexture("assets/tymon1.png");
	Texture2D tymon2 = LoadTexture("assets/tymon2.png");
	Texture2D tymon3 = LoadTexture("assets/tymon3.png");
	Texture2D birb1 = LoadTexture("assets/birb1.png");
	Texture2D birb2 = LoadTexture("assets/birb2.png");
	Texture2D birb3 = LoadTexture("assets/birb3.png");
	Texture2D birb4 = LoadTexture("assets/birb4.png");
	Texture2D horizon = LoadTexture("assets/horizon1.png");
	AddObject(100, 100, 200, tymon1);
	AddObject(-100, 100, 200, tymon2);
	AddObject(100, -100, 200, tymon3);
	AddObject(-100, -100, 200, tymon1);
	AddObject(100, 100, 100, tymon2);
	AddObject(-100, 100, 100, tymon3);
	AddObject(100, -100, 100, tymon1);
	AddObject(-100, -100, 100, tymon2);
	AddTower(-300, 300, birb1);
	AddTower(300, 300, birb2);
	AddTower(-300, 900, birb3);
	AddTower(300, 900, birb4);

	for (int i = 0; i < MAX_OBJECTS; i++)
	{
		objectDrawOrder[i] = objects[i];
	}

	while (!WindowShouldClose()) 
	{
		BeginDrawing();
		ClearBackground(RAYWHITE);
		MoveCamera(&camera);
		DrawHorizon(horizon, &camera);
		SortDrawOrder(objectDrawOrder, MAX_OBJECTS, &camera);
		for (int i = 0; i < MAX_OBJECTS; i++) {
			DrawObject(&objectDrawOrder[i], &camera);
		}
		DrawText("skibiditoilet", 0, 0, 20, LIGHTGRAY);
		DrawText(TextFormat("camx: %.1f", camera.x), 0, 20, 20, LIGHTGRAY);
		DrawText(TextFormat("camy: %.1f", camera.y), 0, 40, 20, LIGHTGRAY);
		DrawText(TextFormat("camz: %.1f", camera.z), 0, 60, 20, LIGHTGRAY);
		DrawText(TextFormat("xdir: %.0f", camera.xDirection), 0, 80, 20, LIGHTGRAY);
		DrawText(TextFormat("ydir: %.0f", camera.yDirection), 0, 100, 20, LIGHTGRAY);
		DrawFPS(5, GetScreenHeight() - 20);
		EndDrawing();
	}
	UnloadImage(icon);
	UnloadTexture(tymon1);
	UnloadTexture(tymon2);
	UnloadTexture(tymon3);
	UnloadTexture(horizon);
	CloseWindow();

	return 0;
}

void SortDrawOrder(PB2Object a[], int n, PB2Camera* camera) 
{
	for (int i = 1; i < n; i++) 
	{
		PB2Object key = a[i];
		int j = i - 1;

		while (j >= 0 && ObjectDistanceToCamera(&a[j], camera) < ObjectDistanceToCamera(&key, camera)) 
		{
			a[j + 1] = a[j];
			j--;
		}
		a[j + 1] = key;
	}
}


void AddObject(float x, float y, float z, Texture2D sprite)
{
	bool created = false;

	for (int i = 0; i < MAX_OBJECTS; i++)
	{
		if (objects[i].active)
		{
			continue;
		}

		objects[i] = CreateObject(x, y, z, sprite);
		created = true;
		break;
	}
}


PB2Object AddTower(float x, float y, Texture2D sprite)
{
	for (int i = -100; i < 300; i += 100)
	{
		AddObject(40 + x, -i, 40 + y, sprite);
		AddObject(-40 + x, -i, 40 + y, sprite);
		AddObject(40 + x, -i, -40 + y, sprite);
		AddObject(-40 + x, -i, -40 + y, sprite);
	}
}
