#include <stdint.h>
#include <string.h>
#include <math.h>

#include "vecmath.h"
#include "inc.h"

float time;
vec3 player_pos;
vec3 player_direction;
float player_yaw;
float walk_time;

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
}

void
game_update(float delta)
{
	int walk = 0;
	float yaw_cosv, yaw_sinv;
	time += delta;

	if(turn_left) {
		player_yaw += delta * 2.0;
	}

	if(turn_right) {
		player_yaw -= delta * 2.0;
	}

	yaw_cosv = cosf(player_yaw);
	yaw_sinv = sinf(player_yaw);

	player_direction[0] = 0.0 * yaw_cosv - 1.0 * yaw_sinv;
	player_direction[1] = 0.0;
	player_direction[2] = 0.0 * yaw_sinv + 1.0 * yaw_cosv;

	vec3 left = { -player_direction[2], 0.0, player_direction[0] };

	if(move_forward) vec3_add_scaled(player_pos, player_pos, player_direction, delta * 2.0);
	if(move_backward) vec3_sub_scaled(player_pos, player_pos, player_direction, delta * 2.0);	
	if(move_left) vec3_add_scaled(player_pos, player_pos, left, delta * 2.0);
	if(move_right) vec3_sub_scaled(player_pos, player_pos, left, delta * 2.0);

	walk = move_forward || move_backward || move_left || move_right;
	if(walk) {
		walk_time += delta;
	} else {
		walk_time = 0;
	}
}

