#include <stdint.h>
#include <string.h>
#include <math.h>

#include "vecmath.h"
#include "inc.h"

static void draw_walls(void);

static float time;

static float yaw;
static vec3 camera_pos;

static mat4 view;
static mat4 floorcast_view;
static float yaw_cosv, yaw_sinv;

int move_forward, move_backward, turn_left, turn_right, move_left, move_right;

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

	update_view(camera_pos, yaw);
}

void
game_render()
{
	memset(pixels, 0, sizeof(pixels));

	draw_sky();

	floorcast();
	draw_walls();

	draw_sprite((vec2){ 0.5, 4.5 }, (vec2){ 0.0, 0.0 }, (vec2){ 8.0 / 128.0, 8.0 / 128.0 });
}

void
draw_walls()
{
	//int zz = (int)(sinf(time) * 2 + 3);
	int zz = 3;

	draw_wall((vec2){ 0.0, 4.0 }, (vec2){ 1.0, 4.0 }, (vec2){ 0.0, 0.0 }, (vec2){ 16.0 / 128.0, 16.0 / 128.0 });
	draw_wall((vec2){ 1.0, 4.0 }, (vec2){ 1.0, 5.0 }, (vec2){ 16.0 / 128.0, 0.0 }, (vec2){ 32.0 / 128.0, 16.0 / 128.0 });
	draw_wall((vec2){ 1.0, 5.0 }, (vec2){ 0.0, 5.0 }, (vec2){ 0.0, 0.0 }, (vec2){ 16.0 / 128.0, 16.0 / 128.0 });
}

