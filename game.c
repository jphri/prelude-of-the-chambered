#include <stdint.h>
#include <string.h>
#include <math.h>

#include "vecmath.h"
#include "inc.h"

static float time;
static float yaw;
static vec3 camera_pos;

static mat4 view;
static mat4 floorcast_view;

static void floorcast(void);
static void draw_walls(void);
static void update_view(void);

static void draw_quad_3d(float x, float y, float z);
static void draw_quad_2d(float x, float y, float w, float h);

static void draw_triangle(const float *p1, const float *p2, const float *p3, uint32_t color);

void
game_update(float delta)
{
	time += delta;
	//yaw = sinf(time * 0.5) * 3.1415926535 * 0.125;

	camera_pos[0] = sinf(time) * 2.0;

	update_view();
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

			vec4 p = { xx, yy, zz, 1.0 };
			mat4_mul_vec4(p, floorcast_view, p);

			int tx = floorf(p[0]);
			int tz = floorf(p[2]);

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
	vec4 p1 = { x - 1.0, y - 1.0, z, 1.0 };
	vec4 p2 = { x + 1.0, y - 1.0, z, 1.0 };
	vec4 p3 = { x + 1.0, y + 1.0, z, 1.0 };
	vec4 p4 = { x - 1.0, y + 1.0, z, 1.0 };

	mat4_mul_vec4(p1, view, p1);
	mat4_mul_vec4(p2, view, p2);
	mat4_mul_vec4(p3, view, p3);
	mat4_mul_vec4(p4, view, p4);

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

static inline float edge_cross(const float *a, const float *b, const float *c) {
    return (c[0] - a[0]) * (b[1] - a[1]) - (c[1] - a[1]) * (b[0] - a[0]);
}

void 
draw_triangle(const float *p1, const float *p2, const float *p3, uint32_t color)
{
	/* this is literally SAT */

	int min_x = (int)fmaxf(0.0f, floorf(fminf(p1[0], fminf(p2[0], p3[0]))));
	int max_x = (int)fminf(WIDTH - 1, ceilf(fmaxf(p1[0], fmaxf(p2[0], p3[0]))));
	int min_y = (int)fmaxf(0.0f, floorf(fminf(p1[1], fminf(p2[1], p3[1]))));
	int max_y = (int)fminf(HEIGHT - 1, ceilf(fmaxf(p1[1], fmaxf(p2[1], p3[1]))));

	float area = edge_cross(p1, p2, p3);
	if (area == 0.0f) return;

	for (int y = min_y; y <= max_y; y++) {
		for (int x = min_x; x <= max_x; x++) {
			float p[2] = { x + 0.5f, y + 0.5f };

			float w0 = edge_cross(p2, p3, p);
			float w1 = edge_cross(p3, p1, p);
			float w2 = edge_cross(p1, p2, p);

			if ((w0 <= 0 && w1 <= 0 && w2 <= 0)) {
				pixels[x + y * WIDTH] = color;
			}
		}
	}
}

void
update_view(void)
{
	mat4_ident(view);
	mat4_ident(floorcast_view);

	const float view_sinv = sinf(-yaw);
	const float view_cosv = cosf(-yaw);
	const float floorcast_sinv = -view_sinv;
	const float floorcast_cosv =  view_cosv;

	mat4_mul(view, view, (mat4) {
		{ view_cosv, 0.0, -view_sinv, 0.0 },
		{ 0.0, 1.0, 0.0, 0.0 },
		{ view_sinv, 0.0, view_cosv, 0.0 },
		{ 0.0, 0.0, 0.0, 1.0 }
	});

	mat4_mul(view, view, (mat4) {
		{ 1.0, 0.0, 0.0, -camera_pos[0], },
		{ 0.0, 1.0, 0.0, -camera_pos[1], },
		{ 0.0, 0.0, 1.0, -camera_pos[2], },
		{ 0.0, 0.0, 0.0, 1.0, },
	});

	mat4_mul(floorcast_view, floorcast_view, (mat4) {
		{ floorcast_cosv, 0.0, -floorcast_sinv, 0.0 },
		{ 0.0, 1.0, 0.0, 0.0 },
		{ floorcast_sinv, 0.0, floorcast_cosv, 0.0 },
		{ 0.0, 0.0, 0.0, 1.0 }
	});

	mat4_mul(floorcast_view, floorcast_view, (mat4) {
		{ 1.0, 0.0, 0.0, camera_pos[0], },
		{ 0.0, 1.0, 0.0, camera_pos[1], },
		{ 0.0, 0.0, 1.0, camera_pos[2], },
		{ 0.0, 0.0, 0.0, 1.0, },
	});
}
