#include <math.h>
#include "rotate.h"

void RotatePoint(float* x, float* y, float angleDegrees)
{
	float angle = angleDegrees * 3.14159265f / 180.0f;
	float cosA = cosf(angle);
	float sinA = sinf(angle);
	float rotatedX = *x * cosA - *y * sinA;
	float rotatedY = *x * sinA + *y * cosA;

	*x = rotatedX;
	*y = rotatedY;
}
