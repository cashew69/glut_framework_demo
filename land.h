#ifndef LAND_H
#define LAND_H

#define LAND_POINT_COUNT 64

void LandInit(void);
void LandUpdate(float deltaTime);
void LandRender(float translate[2], float scale[2], float rotate[1], float rgba[4]);
float LandGetHeightAt(float worldX);
float LandGetScrollSpeed(void);

#endif
