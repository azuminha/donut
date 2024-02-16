#ifndef _DONUT
#define _DONUT

#include <raylib.h>
#include <stdio.h>
#include <math.h>
#include "utils.h"
#include "myqsort.h"

#define MAX(a,b) ((a)>(b)?(a):(b))

#define SCREEN_WIDTH 640
#define SCREEN_HEIGHT 640


void debug_printp2(point2d p);

point2d map(point2d p);
point2d demap(point2d p);

void draw_circle(point2d center, double radius);
point3d rotate_x(point3d p, double a);
point3d rotate_y(point3d p, double a);
point3d rotate_z(point3d p, double a);

#endif
