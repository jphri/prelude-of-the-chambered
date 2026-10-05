#include <stdint.h>
#include <string.h>
#include <math.h>
#include <stdlib.h>

#include "vecmath.h"
#include "inc.h"

float time;
vec3 player_pos;
vec3 player_direction;
float player_yaw;
float walk_time;
Map *current_map;

static void interact(Block *b);

static void player_update(float delta);
static void entity_update(Entity *e, float delta);
static void bat_update(Entity *e, float delta);

static void entity_physics(float delta);
static int is_free(vec2 p);

static struct {
	int blocked;
} block_info[LAST_BLOCK_TYPE] = {
	[BLOCK_TYPE_WALL] = {
		.blocked = 1,
	},
	[BLOCK_TYPE_BARS] = {
		.blocked = 1,
	},
	[BLOCK_TYPE_LOOT] = {
		.blocked = 1,
	},
};

void (*update_tab[])(Entity *e, float delta) = {
	[ENTITY_BAT] = bat_update
};

int move_forward, move_backward, turn_left, turn_right, move_left, move_right, move_inter;

void
game_init()
{
	start_map_init();
	current_map = &start_map;

	player_pos[0] = start_map.spawn[0];
	player_pos[2] = start_map.spawn[1]; 

	player_yaw = M_PI;
}

void
game_update(float delta)
{
	entity_physics(delta);
	player_update(delta);
	if(current_map)
		for(int i = 0; i < 2048; i++) {
			Entity *e = current_map->entities + i;
			if(!e->active)
				continue;
			entity_update(e, delta);
		}
}

void
player_update(float delta)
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

	if(move_inter) {
		vec3 p;
		vec3_add_scaled(p, player_pos, player_direction, 1);
		vec3_floor(p, p);

		int px = p[0];
		int py = p[2];

		Block *b = &current_map->blocks[px + py * current_map->width];
		interact(b);

		move_inter = 0;
	}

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

void
entity_update(Entity *e, float delta)
{
	if(!e->active)
		return;
	e->time += delta;

	if(update_tab[e->type])
		update_tab[e->type](e, delta);
}

void
bat_update(Entity *e, float delta)
{
	e->move_time += delta;
	if(e->move_time > 1.0) {

		e->move_time = 0;
		e->speed[0] = rand() - RAND_MAX / 2;
		e->speed[1] = rand() - RAND_MAX / 2;

		vec2_normalize(e->speed, e->speed);
		vec2_mul(e->speed, e->speed, (vec2){ 0.5, 0.5 });
	}
}

Entity *
create_entity(Map *m, int type)
{
	Entity *e;
	for(e = m->entities; e < m->entities + 2048; e++) {
		if(!e->active)
			break;
	}
	if(e == m->entities + 2048)
		return NULL;
	memset(e, 0, sizeof(*e));
	e->type = type;
	e->active = 1;
	return e;
}

void
remove_entity(Map *m, Entity *e)
{
	(void)m;
	e->active = 0;
}

void
entity_physics(float delta)
{
	Entity *e;
	for(e = current_map->entities; e < current_map->entities + 2048; e++) {
		if(!e->active)
			continue;

		for(int i = 0; i < 8; i++) {
			vec2_add_scaled(e->position, e->position, e->speed, delta / 8);
			if(!is_free(e->position)) {
				vec2_sub_scaled(e->position, e->position, e->speed, delta / 8);
				goto blocked;
			}
		}

	blocked:
		continue;
	}
}

int 
is_free(vec2 p)
{
	const float r = 0.4;
	
	int x0 = (int)floorf(p[0] - r);
	int x1 = (int)floorf(p[0] + r);
	int y0 = (int)floorf(p[1] - r);
	int y1 = (int)floorf(p[1] + r);

	if(block_info[current_map->blocks[x0 + y0 * current_map->width].type].blocked) return 0;
	if(block_info[current_map->blocks[x1 + y0 * current_map->width].type].blocked) return 0;
	if(block_info[current_map->blocks[x0 + y1 * current_map->width].type].blocked) return 0;
	if(block_info[current_map->blocks[x1 + y1 * current_map->width].type].blocked) return 0;

	return 1;
}

void
interact(Block *block)
{
	switch(block->type) {
	case BLOCK_TYPE_VANISH:
		block->type = BLOCK_TYPE_EMPTY;
		break;
	default:
		break;
	}
}
