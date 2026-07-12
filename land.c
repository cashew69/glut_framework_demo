#include <GL/freeglut.h>
#include <math.h>
#include "land.h"
#include "rotate.h"

static float points[LAND_POINT_COUNT][2];
static float phase = 0.0f;
static const float amplitude = 40.0f;
static const float wavelength = 300.0f;
static const float baseHeight = 150.0f;
static const float scrollSpeed = 80.0f;
static const float pi = 3.14159265f;

void LandInit(void)
{
	int i;
	float spacing = 800.0f / (float)(LAND_POINT_COUNT - 1);

	for (i = 0; i < LAND_POINT_COUNT; i++)
	{
		points[i][0] = (float)i * spacing;
		points[i][1] = 0.0f;
	}
}

void LandUpdate(float deltaTime)
{
	phase = phase + deltaTime * scrollSpeed;
}

float LandGetHeightAt(float worldX)
{
	return baseHeight + amplitude * sinf((worldX + phase) / wavelength * 2.0f * pi);
}

float LandGetScrollSpeed(void)
{
	return scrollSpeed;
}

void LandRender(float translate[2], float scale[2], float rotate[1], float rgba[4])
{
	int i;

	glColor4f(rgba[0], rgba[1], rgba[2], rgba[3]);

	glBegin(GL_POINTS);
	for (i = 0; i < LAND_POINT_COUNT; i++)
	{
		float x = points[i][0] * scale[0];
		float topY = LandGetHeightAt(points[i][0]) * scale[1];
		float bottomY = 0.0f;

		RotatePoint(&x, &topY, rotate[0]);
		glVertex2f(translate[0] + x, translate[1] + topY);

		x = points[i][0] * scale[0];
		RotatePoint(&x, &bottomY, rotate[0]);
		glVertex2f(translate[0] + x, translate[1] + bottomY);
	}
	glEnd();
}
