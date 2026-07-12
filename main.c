//																								Shree
// header files
#include <GL/freeglut.h>
#include <GL/gl.h>
#include <GL/glu.h>
#include <math.h>
#include <stdlib.h>

#include "land.h"
#include "triangle.h"
#include "rectangle.h"

// global variable declarations
int bFullScreen = 0;

static const float pi = 3.14159265f;
static const float logicalWidth = 800.0f;
static const float logicalHeight = 600.0f;
static const float playerScreenX = 200.0f;
static const float playerHalfHeight = 20.0f;
static const float jumpStartVelocity = 350.0f;
static const float gravity = -700.0f;
static const float jumpTriggerDistance = 60.0f;
static const float obstacleHalfHeight = 20.0f;
static const float obstacleResetX = 850.0f;
static const float obstacleOffScreenX = -50.0f;
static const float fixedTimeStep = 1.0f / 60.0f;
static const float maxFrameTime = 0.25f;

static float landTranslate[2] = { 0.0f, 0.0f };
static float landScale[2] = { 1.0f, 1.0f };
static float landRotate[1] = { 0.0f };
static float landColor[4] = { 1.0f, 1.0f, 1.0f, 1.0f };

static float playerTranslate[2] = { 0.0f, 0.0f };
static float playerScale[2] = { 1.0f, 1.0f };
static float playerRotate[1] = { 0.0f };
static float playerColor[4] = { 1.0f, 1.0f, 1.0f, 1.0f };

static float obstacleTranslate[2] = { 0.0f, 0.0f };
static float obstacleScale[2] = { 1.0f, 1.0f };
static float obstacleRotate[1] = { 0.0f };
static float obstacleColor[4] = { 1.0f, 1.0f, 1.0f, 1.0f };

static float obstacleWorldX = 850.0f;
static float jumpOffset = 0.0f;
static float jumpVelocity = 0.0f;
static int isJumping = 0;

static int previousTimeMs = 0;
static float accumulator = 0.0f;

// Entry-point function
int main(int argc, char* argv[])
{
	// local variable declarations
	int width = 800;
	int height = 600;
	// local function declarations
	int initialize(void);
	void resize(int, int);
	void display(void);
	void update(void);
	void keyboard(unsigned char, int, int);
	void mouse(int, int, int, int);
	void timer(int);
	void uninitialize(void);

// code
	glutInit(&argc, argv);

	glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGBA);

	glutInitWindowSize(width, height);
	glutInitWindowPosition(100, 100);
	glutCreateWindow("Platformer=RTR018");

	initialize();

	glutReshapeFunc(resize);
	glutDisplayFunc(display);
	glutIdleFunc(update);
	glutKeyboardFunc(keyboard);
	glutMouseFunc(mouse);
	glutTimerFunc(30000, timer, 0);
	glutCloseFunc(uninitialize);

	glutMainLoop();

	return(0);
}

int initialize(void)
{
	// code
	glClearColor(0.0f, 0.0f, 0.0f, 1.0f);

	LandInit();
	TriangleInit();
	RectangleInit();

	previousTimeMs = glutGet(GLUT_ELAPSED_TIME);

	return(0);
}

void resize(int width, int height)
{
	// local variable declarations
	float windowAspect;
	float logicalAspect = logicalWidth / logicalHeight;
	int viewportWidth;
	int viewportHeight;
	int viewportX;
	int viewportY;

	// code
	if (height == 0)
		height = 1;

	windowAspect = (float)width / (float)height;

	if (windowAspect > logicalAspect)
	{
		viewportHeight = height;
		viewportWidth = (int)(height * logicalAspect);
	}
	else
	{
		viewportWidth = width;
		viewportHeight = (int)(width / logicalAspect);
	}

	viewportX = (width - viewportWidth) / 2;
	viewportY = (height - viewportHeight) / 2;

	glViewport(viewportX, viewportY, viewportWidth, viewportHeight);

	glMatrixMode(GL_PROJECTION);
	glLoadIdentity();
	gluOrtho2D(0.0, logicalWidth, 0.0, logicalHeight);
	glMatrixMode(GL_MODELVIEW);
	glLoadIdentity();
}

void simulate(float deltaTime)
{
	// local variable declarations
	float slopeSampleOffset = 10.0f;
	float heightLeft;
	float heightRight;
	float groundHeight;

	// code
	LandUpdate(deltaTime);

	obstacleWorldX = obstacleWorldX - LandGetScrollSpeed() * deltaTime;
	if (obstacleWorldX < obstacleOffScreenX)
		obstacleWorldX = obstacleResetX;

	if (!isJumping && obstacleWorldX > playerScreenX &&
		(obstacleWorldX - playerScreenX) < jumpTriggerDistance)
	{
		isJumping = 1;
		jumpVelocity = jumpStartVelocity;
	}

	if (isJumping)
	{
		jumpOffset = jumpOffset + jumpVelocity * deltaTime;
		jumpVelocity = jumpVelocity + gravity * deltaTime;

		if (jumpOffset <= 0.0f)
		{
			jumpOffset = 0.0f;
			jumpVelocity = 0.0f;
			isJumping = 0;
		}
	}

	groundHeight = LandGetHeightAt(playerScreenX);
	heightLeft = LandGetHeightAt(playerScreenX - slopeSampleOffset);
	heightRight = LandGetHeightAt(playerScreenX + slopeSampleOffset);

	playerTranslate[0] = playerScreenX;
	playerTranslate[1] = groundHeight + playerHalfHeight + jumpOffset;
	playerRotate[0] = atan2f(heightRight - heightLeft, 2.0f * slopeSampleOffset) * 180.0f / pi;

	obstacleTranslate[0] = obstacleWorldX;
	obstacleTranslate[1] = LandGetHeightAt(obstacleWorldX) + obstacleHalfHeight;

	TriangleUpdate(deltaTime);
	RectangleUpdate(deltaTime);
}

void update(void)
{
	// local variable declarations
	int currentTimeMs = glutGet(GLUT_ELAPSED_TIME);
	float frameTime = (float)(currentTimeMs - previousTimeMs) / 1000.0f;

	// code
	previousTimeMs = currentTimeMs;

	if (frameTime > maxFrameTime)
		frameTime = maxFrameTime;

	accumulator = accumulator + frameTime;

	while (accumulator >= fixedTimeStep)
	{
		simulate(fixedTimeStep);
		accumulator = accumulator - fixedTimeStep;
	}

	glutPostRedisplay();
}

void display(void)
{
	// code
	glClear(GL_COLOR_BUFFER_BIT);

	LandRender(landTranslate, landScale, landRotate, landColor);
	RectangleRender(obstacleTranslate, obstacleScale, obstacleRotate, obstacleColor);
	TriangleRender(playerTranslate, playerScale, playerRotate, playerColor);

	glutSwapBuffers();
}

void keyboard(unsigned char key, int x, int y)
{
	// code
	switch (key)
	{
		case 27:
			glutLeaveMainLoop();
			break;
		case 'F':
		case 'f':
			if (bFullScreen == 0)
			{
				glutFullScreen();
				bFullScreen = 1;
			}
			else
			{
				glutLeaveFullScreen();
				bFullScreen = 0;
			}
			break;
		default:
			break;
	}
}

void mouse(int button, int state, int x, int y)
{
	// code
	switch (button)
	{
	case GLUT_LEFT_BUTTON:
		//glutLeaveMainLoop();
		break;
	default:
		break;
	}
}

void timer(int value)
{
	// code
	glutLeaveMainLoop();
}

void uninitialize(void)
{
	// code
}
