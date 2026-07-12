#include <GL/freeglut.h>
#include "rectangle.h"
#include "rotate.h"

static const float localVertices[4][2] =
{
	{ -15.0f, -20.0f },
	{ 15.0f, -20.0f },
	{ 15.0f, 20.0f },
	{ -15.0f, 20.0f }
};

static const int edgeIndices[8] = { 0, 1, 1, 2, 2, 3, 3, 0 };

void RectangleInit(void)
{
}

void RectangleUpdate(float deltaTime)
{
}

void RectangleRender(float translate[2], float scale[2], float rotate[1], float rgba[4])
{
	int i;

	glColor4f(rgba[0], rgba[1], rgba[2], rgba[3]);

	glBegin(GL_LINES);
	for (i = 0; i < 8; i++)
	{
		int idx = edgeIndices[i];
		float x = localVertices[idx][0] * scale[0];
		float y = localVertices[idx][1] * scale[1];

		RotatePoint(&x, &y, rotate[0]);
		glVertex2f(translate[0] + x, translate[1] + y);
	}
	glEnd();
}
