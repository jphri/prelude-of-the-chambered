#include <stdint.h>
#include <string.h>
#include <math.h>

#include "vecmath.h"
#include "inc.h"

static float time;
static float yaw;

static mat4 view;

static void floorcast(void);
static void draw_walls(void);

static void draw_quad_3d(float x, float y, float z);
static void draw_quad_2d(float x, float y, float w, float h);

static void draw_triangle(const float *p1, const float *p2, const float *p3, uint32_t color);

void
game_update(float delta)
{
	time += delta;
	//yaw = sinf(time * 0.5) * 3.1415926535 * 0.125;
}

void
game_render()
{
	memset(pixels, 0, sizeof(pixels));
	floorcast();
	draw_walls();
}

void
floorcast()
{
	float cosv = cosf(yaw);
	float sinv = sinf(yaw);

	for(int y = 0; y < HEIGHT; y++) {
		float yy = 2.0f * ((1 - y / (float)HEIGHT) - 0.5);
		float zz = -(1.0f / yy);

		if(zz < 0)
			zz *= -1.0;

		if(zz > 10.0)
			continue;

		yy *= zz;

		for(int x = 0; x < WIDTH; x++) {
			float xx = 2.0 * (x / (float)WIDTH - 0.5);
			xx *= zz;

			float xp = xx * cosv - zz * sinv;
			float zp = xx * sinv + zz * cosv;

			int tx = floorf(xp);
			int tz = floorf(zp);

			uint32_t t = (uint32_t)tx ^ (uint32_t)tz;
			t = (t ^ 61) ^ (t >> 16);
			t *= 0x85ebca6b;
			t ^= t >> 13;
			t *= 0xc2b2ae35;
			t ^= t >> 16;

			pixels[x + y * WIDTH] = 0xFF000000 | t;
		}
	}
}

void
draw_walls()
{
	//int zz = (int)(sinf(time) * 2 + 3);
	int zz = 3;

	draw_quad_3d(0, 0, 2);
}

void
draw_quad_3d(float x, float y, float z)
{
	vec3 p1 = { x - 1.0, y - 1.0, z };
	vec3 p2 = { x + 1.0, y - 1.0, z };
	vec3 p3 = { x + 1.0, y + 1.0, z };
	vec3 p4 = { x - 1.0, y + 1.0, z };

	float sinv = sinf(-yaw);
	float cosv = cosf(-yaw);

	mat3 rot = {
		{ cosv, 0.0, -sinv, },
		{ 0.0, 1.0, 0.0, },
		{ sinv, 0.0, cosv },
	};

	mat3_mul_vec3(p1, rot, p1);
	mat3_mul_vec3(p2, rot, p2);
	mat3_mul_vec3(p3, rot, p3);
	mat3_mul_vec3(p4, rot, p4);

	p1[0] /= p1[2]; p1[1] /= p1[2];
	p2[0] /= p2[2]; p2[1] /= p2[2];
	p3[0] /= p3[2]; p3[1] /= p3[2];
	p4[0] /= p4[2]; p4[1] /= p4[2];

	p1[0] = (p1[0] * 0.5 + 0.5) * WIDTH; p1[1] = (p1[1] * 0.5 + 0.5) * HEIGHT;
	p2[0] = (p2[0] * 0.5 + 0.5) * WIDTH; p2[1] = (p2[1] * 0.5 + 0.5) * HEIGHT;
	p3[0] = (p3[0] * 0.5 + 0.5) * WIDTH; p3[1] = (p3[1] * 0.5 + 0.5) * HEIGHT;
	p4[0] = (p4[0] * 0.5 + 0.5) * WIDTH; p4[1] = (p4[1] * 0.5 + 0.5) * HEIGHT;

	draw_triangle(p1, p2, p3, 0xFFFFFFFF);
	draw_triangle(p3, p4, p1, 0xFFFFFFFF);
}

void
draw_quad_2d(float xf, float yf, float wf, float hf)
{
	for(int y = yf - hf; y < yf + hf; y++) {
		if(y < 0 || y >= HEIGHT)
			continue;

		for(int x = xf - wf; x < xf + wf; x++) {
			if(x < 0 || x >= WIDTH)
				continue;

			pixels[x + y * WIDTH] = 0xFFFF00FF;
		}
	}
}

void
draw_triangle_flat_bottom(const float *p1, const float *p2, const float *p3, uint32_t color)
{
	const float p12_slope = (p1[0] - p2[0]) / (p1[1] - p2[1]);
	const float p13_slope = (p1[0] - p3[0]) / (p1[1] - p3[1]);

	float x1 = p1[0];
	float x2 = p1[0];

	for(int y = p1[1]; y < p2[1]; y++) {
		if(y < 0 || y >= HEIGHT)
			continue;

		float xs = (x1 < x2) ? x1 : x2;
		float xe = (x2 < x1) ? x1 : x2;

		for(int x = xs; x < xe; x++) {
			if(x < 0 || x >= WIDTH)
				continue;

			pixels[x + y * WIDTH] = color;
		}

		x1 += p12_slope;
		x2 += p13_slope;
	}
}

void
draw_triangle_flat_top(const float *p1, const float *p2, const float *p3, uint32_t color)
{
	const float p23_slope = (p2[0] - p3[0]) / (p2[1] - p3[1]);
	const float p13_slope = (p1[0] - p3[0]) / (p1[1] - p3[1]);

	float x1 = p3[0];
	float x2 = p3[0];

	for(int y = p3[1]; y >= p1[1]; y--) {
		if(y < 0 || y >= HEIGHT)
			continue;
		
		float xs = (x1 < x2) ? x1 : x2;
		float xe = (x2 < x1) ? x1 : x2;

		for(int x = xs; x < xe; x++) {
			if(x < 0 || x >= WIDTH)
				continue;

			pixels[x + y * WIDTH] = color;
		}

		x1 -= p13_slope;
		x2 -= p23_slope;
	}
}

void
draw_triangle(const float *p1, const float *p2, const float *p3, uint32_t color)
{
	const float *tmp;

	if(p1[1] > p2[1]) {
		tmp = p1;
		p1 = p2;
		p2 = tmp;
	}

	if(p2[1] > p3[1]) {
		tmp = p2;
		p2 = p3;
		p3 = tmp;
	}

	if(p1[1] > p2[1]) {
		tmp = p1;
		p1 = p2;
		p2 = tmp;
	}

	if((int)p2[1] == (int)p3[1])
		draw_triangle_flat_bottom(p1, p2, p3, color);
	else if((int)p1[1] == (int)p2[1])
		draw_triangle_flat_top(p1, p2, p3, color);
	else {
		float p4[2] = {
			p1[0] + ((p2[1] - p1[1]) / (p3[1] - p1[1])) * (p3[0] - p1[0]),
			p2[1]
		};
		draw_triangle_flat_bottom(p1, p2, p4, color);
		draw_triangle_flat_top(p2, p4, p3, color);
	}
}
