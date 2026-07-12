#include <GL/freeglut.h>
#include "triangle.h"
#include "rotate.h"

static const float localVertices[3][2] =
{
	{ 0.0f, 20.0f },
	{ -20.0f, -20.0f },
	{ 20.0f, -20.0f }
};

void TriangleInit(void)
{
}

void TriangleUpdate(float deltaTime)
{
}

void TriangleRender(float translate[2], float scale[2], float rotate[1], float rgba[4])
{
	int i;

	glColor4f(rgba[0], rgba[1], rgba[2], rgba[3]);

	glBegin(GL_TRIANGLES);
	for (i = 0; i < 3; i++)
	{
		float x = localVertices[i][0] * scale[0];
		float y = localVertices[i][1] * scale[1];

		RotatePoint(&x, &y, rotate[0]);
		glVertex2f(translate[0] + x, translate[1] + y);
	}
	glEnd();
}
