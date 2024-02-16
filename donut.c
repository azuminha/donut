#include "donut.h"
#include <raylib.h>
#include <stdio.h>

double static_angle = 0;
double n_static_angle = 0;

point3d light1 = {0, 0, 10};
point3d light2 = {-10, -10, -10};
point3d light3 = {-5, 0, -5};
//center nao deve ter passado pela funcao map antes
void draw_circle(point2d center, double radius){
	double angle = 0;
	static display buf[198135*4];

	int buf_index = 0;

	while(angle <= 2*PI){
		for(double i=0; i<2*PI; i+=0.01){
			double r = radius;

			point2d aux = {r*cos(i), r*sin(i)};
			aux.x += center.x; aux.y += center.y;

			point3d tmp3 = {aux.x, aux.y, 0};
			tmp3 = rotate_y(tmp3, angle);
			tmp3 = rotate_z(tmp3, static_angle);
			tmp3 = rotate_x(tmp3, static_angle);
			aux.x = tmp3.x; aux.y = tmp3.y;

			// normal N = tmp3 - center
			point3d cen = {center.x, center.y, 0};
			cen = rotate_y(cen, angle);
			cen = rotate_z(cen, static_angle);
			cen = rotate_x(cen, static_angle);

			point3d N;
			N.x = tmp3.x - cen.x;
			N.y = tmp3.y - cen.y;
			N.z = tmp3.z - cen.z;
			
			//(N ^ light)
			double lv1 = N.x * light1.x + N.y * light1.y + N.z * light1.z;
	//		double lv2 = N.x * light2.x + N.y * light2.y + N.z * light2.z;
	//		double lv3 = N.x * light3.x + N.y * light3.y + N.z * light3.z;
	//		lv2 = 0;
	//		lv3 = 0;
	//		double lv = MAX(MAX(lv1, lv2), lv3);
			double lv = lv1;

//			aux = map(aux);
			if(lv > 0){
				int alp = 255 * lv / 5;
				alp = (alp > 255 ? 255 : alp);
//				DrawPixel(aux.x, aux.y, (Color){0, 255, 0, alp});
				buf[buf_index].p = tmp3;
				buf[buf_index].c = (Color){alp, alp, alp, 255};
			}else{
				buf[buf_index].p = tmp3;
				buf[buf_index].c = (Color){255, 255, 255, 0};
			}
			buf_index++;
		}
		angle += 0.005;
	}

	static_angle += 0.15;
	//n_static_angle += 0.01;
	
	my_qsort(buf, 0, 198135*4-1);
	for(int i=0; i<198135*4; ++i){
		point2d p;
		p.x = buf[i].p.x;
		p.y = buf[i].p.y;
		p = map(p);
		DrawPixel(p.x, p.y, buf[i].c);
	}
}

point3d rotate_z(point3d p, double a){
    double Rz[3][3] = {{1, 0, 0}, {0, cos(a), -sin(a)}, {0, sin(a), cos(a)}};
    point3d rp;
    rp.x = Rz[0][0]*p.x + Rz[0][1]*p.y + Rz[0][2]*p.z;
    rp.y = Rz[1][0]*p.x + Rz[1][1]*p.y + Rz[1][2]*p.z;
    rp.z = Rz[2][0]*p.x + Rz[2][1]*p.y + Rz[2][2]*p.z;
    return rp;
}

point3d rotate_y(point3d p, double a){
    double Ry[3][3] = {{cos(a), 0, sin(a)}, {0, 1, 0}, {-sin(a), 0, cos(a)}};
    point3d rp;
    rp.x = Ry[0][0]*p.x + Ry[0][1]*p.y + Ry[0][2]*p.z;
    rp.y = Ry[1][0]*p.x + Ry[1][1]*p.y + Ry[1][2]*p.z;
    rp.z = Ry[2][0]*p.x + Ry[2][1]*p.y + Ry[2][2]*p.z;
    return rp;
}

point3d rotate_x(point3d p, double a){
    const double Rx[3][3] = {{cos(a), -sin(a), 0}, {sin(a), cos(a), 0}, {0, 0, 1}};
    point3d rp;
    rp.x = Rx[0][0]*p.x + Rx[0][1]*p.y + Rx[0][2]*p.z;
    rp.y = Rx[1][0]*p.x + Rx[1][1]*p.y + Rx[1][2]*p.z;
    rp.z = Rx[2][0]*p.x + Rx[2][1]*p.y + Rx[2][2]*p.z;
    return rp;
}

point2d map(point2d p){
    point2d r;
    r.x = SCREEN_WIDTH/2 * (p.x + 1);
    r.y = -1*SCREEN_HEIGHT/2 * (p.y + 1) + SCREEN_HEIGHT;
    return r;
}

point2d demap(point2d r){
    point2d p;
    p.x = r.x * 2 / SCREEN_WIDTH - 1;
    p.y = -1*(r.y - SCREEN_HEIGHT) * 2 / SCREEN_HEIGHT - 1;
    return p;
}

void debug_printp2(point2d p){
    printf("x: %lf y: %lf\n", p.x, p.y);
}
