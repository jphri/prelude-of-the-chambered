#include <stdint.h>
#include <string.h>
#include <math.h>

#include "vecmath.h"
#include "inc.h"

float time;

static float yaw;
static vec3 camera_pos;
static vec3 actual_camera;
static float walk_time;

static float yaw_cosv, yaw_sinv;
int move_forward, move_backward, turn_left, turn_right, move_left, move_right;

uint32_t map_width = 5;
uint32_t map_height = 5;
uint32_t *map_blocks = (uint32_t[]){
	0, 0, 0, 0, 0, 
	0, BLOCK_WATER, BLOCK_SIMPLE_WALL, BLOCK_WATER, 0,
	0, BLOCK_SIMPLE_WALL, BLOCK_SIMPLE_WALL, BLOCK_SIMPLE_WALL, 0,
	0, BLOCK_WATER, BLOCK_SIMPLE_WALL, BLOCK_WATER, 0,
	0, 0, 0, 0, 0,
};

void
game_init()
{
	floor_color = 0xff0270de;
	ceil_color = 0xff0270de;
	wall_color = 0xff0270de;
}

void
game_update(float delta)
{
	int walk = 0;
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

	walk = move_forward || move_backward || move_left || move_right;
	if(walk) {
		walk_time += delta;
	} else {
		walk_time = 0;
	}

	vec3_dup(actual_camera, camera_pos);
	actual_camera[0] += (sinf(walk_time * 1.5f * 2 * M_PI) * 0.025f) * left[0];
	actual_camera[1]  = fabsf(cosf(walk_time * 1.5f * 2 * M_PI) * 0.05f);
	actual_camera[2] += (sinf(walk_time * 1.5f * 2 * M_PI) * 0.025f) * left[2];

	update_view(actual_camera, yaw);
}

void
game_render()
{
	memset(pixels, 0, sizeof(pixels));

	//draw_sky();
	ceilcast();
	floorcast();
	draw_walls();
	draw_sprites();
}

