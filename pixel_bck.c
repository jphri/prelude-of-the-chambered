#include <stdint.h>

#include "vecmath.h"
#include "pixel_rend.h"

#define ASPECT ((float)WIDTH / HEIGHT)
#define INV_ASPECT (1.0f / ASPECT)

#define FOV (1.19175359259421f)
#define INV_FOV (1.0f / FOV)

mat4 view, floorcast_view;
float camera_yaw, camera_height;

void
draw_floorcast(Plane *plane, float height)
{
	int plane_w = plane->xmax - plane->xmin + 1;
	int y_min, y_max;

	if(camera_height == height)
		return;

	if(height < camera_height) {
		y_min = HEIGHT / 2;
		y_max = HEIGHT;
	} else {
		y_min = 0;
		y_max = HEIGHT / 2;
	}

	const float inv_h = 1.0f / (HEIGHT);
	const float inv_w = 1.0f / (WIDTH - 1);

	const float yy_min   = 2.0f * (1 - y_min * inv_h - 0.5f) * FOV;
	const float yy_max   = 2.0f * (1 - y_max * inv_h - 0.5f) * FOV;
	const float yy_delta = (yy_max - yy_min) / (y_max - y_min);

	float yy = yy_min;

	for(int y = y_min; y < y_max; y++, yy += yy_delta) {
		const float zz = (height - camera_height) / yy;

		if(zz < 0.0f)
			continue;

		const float inv_zz = 1.0f / zz;

		vec4 p1 = { -zz * ASPECT * FOV, yy, zz, 1.0f };
		vec4 p2 = {  zz * ASPECT * FOV, yy, zz, 1.0f };

		mat4_mul_vec4(p1, floorcast_view, p1);
		mat4_mul_vec4(p2, floorcast_view, p2);

		const vec2 w_delta = { (p2[0] - p1[0]) * inv_w, (p2[2] - p1[2]) * inv_w };
		vec2 w = { p1[0], p1[2] };

		const int row_offset = y * WIDTH;

		for(int x = 0; x < WIDTH; vec2_add(w, w, w_delta), x++) {
			vec2 uv;

			const int pix = row_offset + x;

			if(z_buffer[pix] > inv_zz)
				continue;

			vec2_floor(uv, w);
			const int wx_tile = w[0];
			const int wy_tile = w[1];
			vec2_sub(uv, w, uv);

			if(!(wx_tile >= plane->xmin && wy_tile >= plane->ymin && wx_tile <= plane->xmax && wy_tile <= plane->ymax))
				continue;

			int data_x = wx_tile - plane->xmin;
			int data_y = wy_tile - plane->ymin;
			PlaneElement *cell = &plane->data[data_x + data_y * plane_w];

			if(cell->t == -1)
				continue;

			float tile_x = (int)(cell->t % 8) * 16.0f / 128.0f;
			float tile_y = (int)(cell->t / 8) * 16.0f / 128.0f;
			vec2_mul(uv, uv, (vec2){ 16.0f / 128.0f, 16.0f / 128.0f });
			vec2_add(uv, uv, (vec2){ tile_x, tile_y });

			pixels[pix] = 0xFF000000 | sample_texture_color(&floors_texture, uv, cell->color);
			z_buffer[pix] = inv_zz;
		}
	}
}

void
draw_sprite(vec2 position, vec2 uv1, vec2 uv2, uint32_t color)
{
	vec4 p = { position[0], 0.0f, position[1], 1.0f };
	mat4_mul_vec4(p, view, p);
	p[0] *= INV_ASPECT * INV_FOV;

	if(p[2] <= 0.1f)
		return;

	if(p[2] >= MAX_VIEW_Z)
		return;

	float inv_z = 1.0f / p[2];

	p[0] *= inv_z;
	p[1] *= inv_z;

	if(p[0] < -2.0f || p[0] > 2.0f)
		return;

	p[0] = (p[0] * 0.5f + 0.5f) * WIDTH;
	p[1] = (p[1] * 0.5f + 0.5f) * HEIGHT;

	float x1 = ((-0.25f * INV_ASPECT * INV_FOV * inv_z) * 0.5f + 0.5f) * WIDTH;
	float x2 = (( 0.25f * INV_ASPECT * INV_FOV * inv_z) * 0.5f + 0.5f) * WIDTH;

	float y1 = ((-0.25f * INV_FOV * inv_z) * 0.5f + 0.5f) * HEIGHT;
	float y2 = (( 0.25f * INV_FOV * inv_z) * 0.5f + 0.5f) * HEIGHT;

	float width = x2 - x1;
	float height = y2 - y1;

	if(width <= 0 || height <= 0)
		return;

	float u_delta = 0.5f * (uv2[0] - uv1[0]) / width;
	float v_delta = 0.5f * (uv2[1] - uv1[1]) / height;

	float y_min = p[1] - height;
	float y_max = p[1] + height;
	float v_min = uv1[1];

	if(y_min < 0) {
		v_min += v_delta * (-y_min);
		y_min = 0;
	}

	if(y_max > HEIGHT)
		y_max = HEIGHT;

	float x_min = p[0] - width;
	float x_max = p[0] + width;
	float u_min = uv1[0];

	if(x_min < 0) {
		u_min += u_delta * (-x_min);
		x_min = 0;
	}

	if(x_max > WIDTH)
		x_max = WIDTH;

	float u, v;
	int x, y;

	for(y = y_min, v = v_min; y < y_max; y++, v += v_delta) {
		const int row_offset = WIDTH * y;
		for(x = x_min, u = u_min; x < x_max; x++, u += u_delta) {
			const int pix = row_offset + x;

			if(z_buffer[pix] >= inv_z)
				continue;

			uint32_t sample = sample_texture_color(&sprites_texture, (vec2){ u, v }, color);
			if(sample == 0xFFFF00FF)
				continue;

			pixels[x + y * WIDTH] = sample;
			z_buffer[x + y * WIDTH] = inv_z;
		}
	}
}

void
draw_wall(vec2 pp1, vec2 pp2, vec2 uv1, vec2 uv2, uint32_t color)
{
	vec4 v1_bottom = { pp1[0], -1.0f, pp1[1], 1.0f };
	vec4 v2_bottom = { pp2[0], -1.0f, pp2[1], 1.0f };

	float u1 = uv1[0], u2 = uv2[0];

	vec4 v1, v2;
	mat4_mul_vec4(v1, view, v1_bottom);
	mat4_mul_vec4(v2, view, v2_bottom);

	v1[0] *= INV_ASPECT * INV_FOV;
	v2[0] *= INV_ASPECT * INV_FOV;

	if(v1[2] >= MAX_VIEW_Z && v2[2] >= MAX_VIEW_Z) return;

	if (v1[2] <= 0.1f && v2[2] <= 0.1f) return;

	if(v1[2] < 0.1f) {
		const float t = (0.1f - v1[2]) / (v2[2] - v1[2]);
		v1[0] += t * (v2[0] - v1[0]);
		v1[1] += t * (v2[1] - v1[1]);
		v1[2] = 0.1f;

		u1 += t * (u2 - u1);
	}

	if(v2[2] < 0.1f) {
		const float t = (0.1f - v2[2]) / (v1[2] - v2[2]);
		v2[0] += t * (v1[0] - v2[0]);
		v2[1] += t * (v1[1] - v2[1]);
		v2[2] = 0.1f;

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

	screen_x1 = ceilf(screen_x1);
	screen_x2 = floorf(screen_x2);

	if(screen_x1 < 0 && screen_x2 < 0) return;
	if(screen_x1 >= WIDTH && screen_x2 >= WIDTH) return;

	float inv_u1 = u1 * inv_z1;
	float inv_u2 = u2 * inv_z2;

	float delta_x = 1.0f / (screen_x2 - screen_x1);

	for (int x = screen_x1; x <= screen_x2; x++) {
		if(x < 0 || x >= WIDTH) continue;

		float t = (float)(x - screen_x1) * delta_x;
		float current_inv_z = inv_z1 + t * (inv_z2 - inv_z1);

		float inv_u = inv_u1 + t * (inv_u2 - inv_u1);
		float u = inv_u / current_inv_z;

		float y_bottom_proj = (camera_height + -0.5f) * INV_FOV * current_inv_z;
		float y_top_proj    = (camera_height +  0.5f) * INV_FOV * current_inv_z;

		int y_bottom = (int)((y_bottom_proj * 0.5f + 0.5f) * HEIGHT);
		int y_top    = (int)((y_top_proj    * 0.5f + 0.5f) * HEIGHT);

		for(int y = y_bottom; y <= y_top; y++) {
			if(y < 0 || y >= HEIGHT) continue;

			if(current_inv_z < z_buffer[x + y * WIDTH])
				continue;

			float v = (float)(y - y_bottom) / (y_top - y_bottom);
			v = uv1[1] + v * (uv2[1] - uv1[1]);

			pixels[x + y * WIDTH] = sample_texture_color(&walls_texture, (vec2){ u, v }, color);
			z_buffer[x + y * WIDTH] = current_inv_z;
		}
	}
}

void
draw_sky()
{
	float v_delta = 1.0f / HEIGHT;
	float u_delta = 0.25f / WIDTH;

	float v = 0.05f + -camera_height / 16.0f;
	for(int y = 0; y < HEIGHT / 2; y++) {
		float u = (-camera_yaw / (M_PI * 2.0f));
		for(int x = 0; x < WIDTH; x++) {
			if(z_buffer[x + y * WIDTH] == 0.0f)
				pixels[x + y * WIDTH] = sample_texture_color(&sky_texture, (vec2){ u, v }, 0xFFFFFFFF);
			u += u_delta;
		}
		v += v_delta;
	}
}

void
set_draw_camera(vec3 position, float yaw)
{
	mat4_ident(view);
	mat4_ident(floorcast_view);

	const float view_sinv = sinf(-yaw);
	const float view_cosv = cosf(-yaw);
	const float floorcast_sinv = -view_sinv;
	const float floorcast_cosv =  view_cosv;

	camera_yaw = yaw;
	camera_height = position[1];

	mat4_mul(view, view, (mat4) {
		{ view_cosv, 0.0f, -view_sinv, 0.0f },
		{ 0.0f, 1.0f, 0.0f, 0.0f },
		{ view_sinv, 0.0f, view_cosv, 0.0f },
		{ 0.0f, 0.0f, 0.0f, 1.0f }
	});

	mat4_mul(view, view, (mat4) {
		{ 1.0f, 0.0f, 0.0f, -position[0], },
		{ 0.0f, 1.0f, 0.0f,  position[1], },
		{ 0.0f, 0.0f, 1.0f, -position[2], },
		{ 0.0f, 0.0f, 0.0f, 1.0f, },
	});

	mat4_mul(floorcast_view, floorcast_view, (mat4) {
		{ 1.0f, 0.0f, 0.0f, position[0], },
		{ 0.0f, 1.0f, 0.0f, position[1], },
		{ 0.0f, 0.0f, 1.0f, position[2], },
		{ 0.0f, 0.0f, 0.0f, 1.0f, },
	});

	mat4_mul(floorcast_view, floorcast_view, (mat4) {
		{ floorcast_cosv, 0.0f, -floorcast_sinv, 0.0f },
		{ 0.0f, 1.0f, 0.0f, 0.0f },
		{ floorcast_sinv, 0.0f, floorcast_cosv, 0.0f },
		{ 0.0f, 0.0f, 0.0f, 1.0f }
	});
}

void
gfx_post()
{
	static const uint32_t kernel[4][4] = {
		{ 0,  8,  2, 10},
		{12,  4, 14,  6},
		{ 3, 11,  1,  9},
		{15,  7, 13,  5}
	};

	const float slope = (1.0f) / (MIN_VIEW_Z - MAX_VIEW_Z);

	for(int y = 0; y < HEIGHT; y++)
		for(int x = 0; x < WIDTH; x++) {
			uint32_t pixel = pixels[x + y * WIDTH];
			int32_t r = (pixel >> 16) & 0xFF;
			int32_t g = (pixel >>  8) & 0xFF;
			int32_t b = (pixel >>  0) & 0xFF;

			float z = 1.0f / z_buffer[x + y * WIDTH];
			float sl = slope * (z - MAX_VIEW_Z);

			int32_t br = (sl) * 0xFF;
			if(br > 0xFF)
				br = 0xFF;

			r = (int32_t)(r * br) >> 8;
			g = (int32_t)(g * br) >> 8;
			b = (int32_t)(b * br) >> 8;

			(void)kernel;

			int32_t threshold = kernel[y % 4][x % 4];
			r = r + (threshold - 8) * 1;
			g = g + (threshold - 8) * 1;
			b = b + (threshold - 8) * 1;

			if(r < 0) r = 0;
			if(g < 0) g = 0;
			if(b < 0) b = 0;

			if(r > 0xFF) r = 0xFF;
			if(g > 0xFF) g = 0xFF;
			if(b > 0xFF) b = 0xFF;

			r &= 0xF0;
			g &= 0xF0;
			b &= 0xF0;

			pixels[x + y * WIDTH] =
				0xFF000000
				| r << 16
				| g <<  8
				| b <<  0;
		}
}

