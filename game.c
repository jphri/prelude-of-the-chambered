#include <stdint.h>
#include <string.h>
#include <stdlib.h>
#include <math.h>

#include "vecmath.h"
#include "inc.h"

static float time;
static float yaw;
static vec3 camera_pos;

static mat4 view;
static mat4 floorcast_view;
static float yaw_cosv, yaw_sinv;

int move_forward, move_backward, turn_left, turn_right, move_left, move_right;

static void floorcast(void);
static void draw_walls(void);
static void update_view(void);

static unsigned char *pixel_position;

static void draw_quad_3d(float x, float y, float z);
static void draw_quad_2d(float xf, float yf, float wf, float hf);
static void draw_line_2d(float x1, float y1, float x2, float y2, uint32_t color);

static void draw_wall(vec2 p1, vec2 p2);

void
game_update(float delta)
{
	time += delta;

	if(turn_left) {
		yaw += delta * 2.0;
	}

	if(turn_right) {
		yaw -= delta * 2.0;
	}

	yaw_cosv = cosf(yaw);
	yaw_sinv = sinf(yaw);

	vec3 forward = {
		0.0 * yaw_cosv - 1.0 * yaw_sinv,
		0.0,
		0.0 * yaw_sinv + 1.0 * yaw_cosv
	};

	vec3 left = { -forward[2], 0.0, forward[0] };

	if(move_forward) vec3_add_scaled(camera_pos, camera_pos, forward, delta * 2.0);	
	if(move_backward) vec3_sub_scaled(camera_pos, camera_pos, forward, delta * 2.0);	
	if(move_left) vec3_add_scaled(camera_pos, camera_pos, left, delta * 2.0);
	if(move_right) vec3_sub_scaled(camera_pos, camera_pos, left, delta * 2.0);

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
		float zz = -(0.5 / yy);

		if(zz < 0) {
			continue;
		}

		for(int x = 0; x < WIDTH; x++) {
			float xx = 2.0 * (x / (float)WIDTH - 0.5);
			xx *= zz;

			vec4 p = { xx, yy, zz, 1.0 };
			mat4_mul_vec4(p, floorcast_view, p);

			vec2 tile_coord = { p[0] / 1.0, p[2] / 1.0 };
			vec2 tile_index = { floorf(tile_coord[0]), floorf(tile_coord[1]) };

			vec2 uv = { 
				tile_coord[0] - tile_index[0],
				tile_coord[1] - tile_index[1]
			};
			vec2_mul(uv, uv, (vec2){ 16, 16 });

			uint32_t t = (uint32_t)tile_index[0] ^ (uint32_t)tile_index[1];
			t = (t ^ 61) ^ (t >> 16);
			t *= 0x85ebca6b;
			t ^= t >> 13;
			t *= 0xc2b2ae35;
			t ^= t >> 16;

			t %= 4;

			int tile_x = (t % 8) * 16;
			int tile_y = (t / 8) * 16;

			pixels[x + y * WIDTH] = 0xFF000000 | floors_texture[(tile_x + (int)uv[0]) + (tile_y + (int)uv[1]) * 128];
		}
	}
}

void
draw_walls()
{
	//int zz = (int)(sinf(time) * 2 + 3);
	int zz = 3;

	draw_wall((vec2){ 0.0, 4.0 }, (vec2){ 1.0, 4.0 });
	draw_wall((vec2){ 1.0, 4.0 }, (vec2){ 1.0, 5.0 });
	draw_wall((vec2){ 1.0, 5.0 }, (vec2){ 0.0, 5.0 });
}

void
draw_wall(vec2 pp1, vec2 pp2)
{
	vec4 v1_bottom = { pp1[0], -1.0, pp1[1], 1.0 };
	vec4 v2_bottom = { pp2[0], -1.0, pp2[1], 1.0 };

	float u1 = 0.0, u2 = 1.0;

	vec4 v1, v2;
	mat4_mul_vec4(v1, view, v1_bottom);
	mat4_mul_vec4(v2, view, v2_bottom);

	if (v1[2] <= 0.1f && v2[2] <= 0.1f) return;

	if(v1[2] < 0.1) {
		const float t = (0.1 - v1[2]) / (v2[2] - v1[2]);
		v1[0] += t * (v2[0] - v1[0]);
		v1[1] += t * (v2[1] - v1[1]);
		v1[2] = 0.1;

		u1 += t * (u2 - u1);
	}

	if(v2[2] < 0.1) {
		const float t = (0.1 - v2[2]) / (v1[2] - v2[2]);
		v2[0] += t * (v1[0] - v2[0]);
		v2[1] += t * (v1[1] - v2[1]);
		v2[2] = 0.1;

		u2 += t * (u1 - u2);
	}

	float inv_z1 = 1.0f / v1[2];
	float inv_z2 = 1.0f / v2[2];

	float screen_x1 = ((v1[0] * inv_z1) * 0.5f + 0.5f) * WIDTH;
	float screen_x2 = ((v2[0] * inv_z2) * 0.5f + 0.5f) * WIDTH;

	if (screen_x1 > screen_x2) {
		float tmp = screen_x1; screen_x1 = screen_x2; screen_x2 = tmp;
		vec4 tmp_v = { v1[0], v1[1], v1[2], v1[3] };
		v1[0] = v2[0]; v1[1] = v2[1]; v1[2] = v2[2]; v1[3] = v2[3];
		v2[0] = tmp_v[0]; v2[1] = tmp_v[1]; v2[2] = tmp_v[2]; v2[3] = tmp_v[3];
		inv_z1 = 1.0f / v1[2];
		inv_z2 = 1.0f / v2[2];
		tmp = u1; u1 = u2; u2 = tmp;
	}

	float inv_u1 = u1 * inv_z1;
	float inv_u2 = u2 * inv_z2;

	float delta_x = 1.0 / (screen_x2 - screen_x1);
	
	for (int x = screen_x1; x <= screen_x2; x++) {
		if(x < 0 || x >= WIDTH) continue;

		float t = (float)(x - screen_x1) * delta_x;
		float current_inv_z = inv_z1 + t * (inv_z2 - inv_z1);

		float inv_u = inv_u1 + t * (inv_u2 - inv_u1);
		float u = inv_u / current_inv_z;

		float y_bottom_proj = -0.5 * current_inv_z;
		float y_top_proj    =  0.5 * current_inv_z;

		int y_bottom = (int)((y_bottom_proj * 0.5f + 0.5f) * HEIGHT);
		int y_top    = (int)((y_top_proj    * 0.5f + 0.5f) * HEIGHT);

		for(int y = y_bottom; y < y_top; y++) {
			if(y < 0 || y >= HEIGHT) continue;

			if(current_inv_z < z_buffer[x + y * WIDTH])
				continue;

			float v = (float)(y - y_bottom) / (y_top - y_bottom);

			int tex_x = u * 16;
			int tex_y = v * 16;

			pixels[x + y * WIDTH] = walls_texture[tex_x + tex_y * 128];
			z_buffer[x + y * WIDTH] = current_inv_z;
		}
	}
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

	draw_quad_2d(p1[0], p1[1], 4, 4);
	draw_quad_2d(p2[0], p2[1], 4, 4);

	draw_line_2d(p1[0], p1[1], p2[0], p2[1], 0xFFFFFF00);
	draw_line_2d(p2[0], p2[1], p3[0], p3[1], 0xFFFFFF00);
	draw_line_2d(p3[0], p3[1], p4[0], p4[1], 0xFFFFFF00);
	draw_line_2d(p4[0], p4[1], p1[0], p1[1], 0xFFFFFF00);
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

			pixels[x + y * WIDTH] = 0xFFFFFF00;
		}
	}
}

void
draw_line_2d(float x1, float y1, float x2, float y2, uint32_t color)
{
	int x0 = (int)roundf(x1);
	int y0 = (int)roundf(y1);
	int x1_i = (int)roundf(x2);
	int y1_i = (int)roundf(y2);

	int dx = abs(x1_i - x0);
	int sx = x0 < x1_i ? 1 : -1;
	int dy = -abs(y1_i - y0);
	int sy = y0 < y1_i ? 1 : -1;
	int err = dx + dy;

	while (1) {
		if (x0 >= 0 && x0 < WIDTH && y0 >= 0 && y0 < HEIGHT) {
			pixels[x0 + y0 * WIDTH] = color;
		}

		if (x0 == x1_i && y0 == y1_i) break;

		int e2 = 2 * err;
		if (e2 >= dy) {
			err += dy;
			x0 += sx;
		}
		if (e2 <= dx) {
			err += dx;
			y0 += sy;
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
		{ 1.0, 0.0, 0.0, camera_pos[0], },
		{ 0.0, 1.0, 0.0, camera_pos[1], },
		{ 0.0, 0.0, 1.0, camera_pos[2], },
		{ 0.0, 0.0, 0.0, 1.0, },
	});

	mat4_mul(floorcast_view, floorcast_view, (mat4) {
		{ floorcast_cosv, 0.0, -floorcast_sinv, 0.0 },
		{ 0.0, 1.0, 0.0, 0.0 },
		{ floorcast_sinv, 0.0, floorcast_cosv, 0.0 },
		{ 0.0, 0.0, 0.0, 1.0 }
	});
}
