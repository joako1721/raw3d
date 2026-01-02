#include <cmath>
#include <iostream>
#include <raylib.h>
#include <raymath.h>
#include <vector>

constexpr Color R_BACKGROUND{0x1b, 0x1b, 0x1b, 0xff};
constexpr Color R_FOREGROUND{0x85, 0xB4, 0x75, 0xff};
constexpr int VERTEX_SIZE = 10;
constexpr int WINDOW_WIDTH = 800;
constexpr int WINDOW_HEIGHT = 800;
constexpr Vector2 WINDOW_SIZE{WINDOW_WIDTH, WINDOW_HEIGHT};

// transformo puntos en un eje de cordenadas
// (-1; 1)+1 -> (0; 2)/2 -> (0; 1)*ws -> (0; ws)
Vector2 Screen(Vector2 vector)
{
	return (Vector2){.x = ((vector.x + 1) / 2) * WINDOW_WIDTH,
					 .y = ((1 - (vector.y + 1) / 2)) * WINDOW_HEIGHT};
}

Vector2 Project(Vector3 vector)
{
	return (Vector2){
		.x = vector.x / vector.z,
		.y = vector.y / vector.z,
	};
}

Vector3 RotateX(Vector3 vector, float angle)
{
	float c = cos(angle);
	float s = sin(angle);
    return (Vector3){
        .x = vector.x,
        .y = vector.y * c - vector.z * s,
        .z = vector.y * s + vector.z * c,
    };
}

Vector3 RotateY(Vector3 vector, float angle)
{
	float c = cos(angle);
	float s = sin(angle);
	return (Vector3){
        .x = vector.x * c - vector.z * s,
        .y = vector.y,
        .z = vector.x * s + vector.z * c,
    };
}

Vector3 RotateZ(Vector3 vector, float angle)
{
	float c = cos(angle);
	float s = sin(angle);
	return (Vector3){
        .x = vector.x * c - vector.y * s,
        .y = vector.x * s + vector.y * c,
        .z = vector.z
    };
}

Vector3 TranslateX(Vector3 vector, float translate)
{
	return (Vector3){
        .x = vector.x + translate,
        .y = vector.y,
        .z = vector.z,
    };
}

Vector3 TranslateY(Vector3 vector, float translate)
{
	return (Vector3){
        .x = vector.x,
        .y = vector.y + translate,
        .z = vector.z,
    };
}

Vector3 TranslateZ(Vector3 vector, float translate)
{
	return (Vector3){
        .x = vector.x,
        .y = vector.y,
        .z = vector.z + translate,
    };
}

void Point(Vector2 point)
{
	DrawRectangle(point.x - ((float)VERTEX_SIZE / 2),
				  point.y - ((float)VERTEX_SIZE / 2),
				  VERTEX_SIZE,
				  VERTEX_SIZE,
				  R_FOREGROUND);
}

void Line(Vector2 start, Vector2 end){
    DrawLineV(start, end, R_FOREGROUND);
}

void Vertex(Vector3 a, Vector3 b){
}

int main()
{
	InitWindow(WINDOW_WIDTH, WINDOW_HEIGHT, "raw3d");
	Vector3 points[] = {
        { 0.25,  0.25,  0.25},
		{-0.25,  0.25,  0.25},
		{-0.25, -0.25,  0.25},
        { 0.25, -0.25,  0.25},

        { 0.25,  0.25, -0.25},
        {-0.25,  0.25, -0.25},
		{-0.25, -0.25, -0.25},
		{ 0.25, -0.25, -0.25},
	};

    std::vector<std::vector<int>> lines = {
        {0, 1, 2, 3},
        {4, 5, 6, 7},
        {0, 4},
        {1, 5},
        {2, 6},
        {3, 7},
    };


	SetTargetFPS(60);
	float dt = 1.0f / 60.0f;
    float dz = 1;
	float angleX = 0;
	float angleY = 40;
	float angleZ = 0;
	while(!WindowShouldClose())
	{
		BeginDrawing();
		angleY += 0.1*PI * dt;
		ClearBackground(R_BACKGROUND);
		// for(auto& point : points)
		// {
		// 	Point(Screen(Project(TranslateZ(RotateZ(RotateX(RotateY(point, angle), 0), 0), dz))));
		// }

        // Vertex(points[0], points[1]);
        for (int line = 0; line < lines.size(); line++) {
            for(int point_index = 0; point_index < lines[line].size(); point_index++){
                Vector3 a = points[lines[line][point_index]];
                Vector3 b = points[lines[line][(point_index+1)%lines[line].size()]];
                Line(Screen(Project(TranslateZ(RotateZ(RotateX(RotateY(a, angleY), angleX), angleZ), dz))),
                     Screen(Project(TranslateZ(RotateZ(RotateX(RotateY(b, angleY), angleX), angleZ), dz))));
            }
        }
		EndDrawing();
	}
	return 0;
}
