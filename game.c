#include <stdint.h>
#include <string.h>
#include <math.h>
#include <stdlib.h>
#include <assert.h>

#include "vecmath.h"
#include "inc.h"

float time;
Entity player;
Map *current_map;
MapConfig *current_map_config;

static void entity_update(Entity *e, float delta);

static void entity_physics(float delta);
static void entity_physics_proc(Entity *e, float delta);
static int is_free(vec2 p);

static void transport_step_in(Block *block, Entity *e);
static void transport_step_out(Block *block, Entity *e);

static void init_entities(void);
static void init_maps(void);
static int find_map_config(const char *name);
static void switch_level(int mapid, vec2 position);

static int entity_type_player;

static struct {
	int blocked;
	void (*step_in)(Block *block, Entity *e);
	void (*step_out)(Block *block, Entity *e);
} block_info[LAST_BLOCK_TYPE] = {
	[BLOCK_TYPE_WALL] = {
		.blocked = 1,
	},
	[BLOCK_TYPE_BARS] = {
		.blocked = 1,
	},
	[BLOCK_TYPE_LOOT] = {
		.blocked = 0,
	},
	[BLOCK_TYPE_VANISH] = { .blocked = 1 },
	[BLOCK_TYPE_LADDER] = { .step_in = transport_step_in, .step_out = transport_step_out, },
	[BLOCK_TYPE_LADDER_UPPER] = { .step_in = transport_step_in, .step_out = transport_step_out, },
};

void (*update_tab[32])(Entity *e, float delta) = {
};

int move_forward, move_backward, turn_left, turn_right, move_left, move_right, move_inter;

static struct {
	int mapid;
	vec2 position;
} change_map;
static int change_map_requested;

void
game_init()
{
	init_entities();
	init_maps();

	int mapid = find_map_config("start");
	current_map_config = map_config_tab[mapid];
	current_map = &map_tab[mapid];

	entity_type_player = entity_name_to_typeid("player");

	player.type        = entity_type_player;
	player.active      = 1;
	player.position[0] = current_map->spawn[0];
	player.position[1] = current_map->spawn[1]; 
	player.yaw = M_PI;
}

void
game_update(float delta)
{
	time += delta;
	entity_physics(delta);

	entity_update(&player, delta);
	if(current_map)
		for(int i = 0; i < 2048; i++) {
			Entity *e = current_map->entities + i;
			if(!e->active)
				continue;
			entity_update(e, delta);
		}

	if(change_map_requested) {
		change_map_requested = 0;
		current_map_config = map_config_tab[change_map.mapid];
		current_map = &map_tab[change_map.mapid];
		vec2_dup(player.position, change_map.position);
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

	int old, new;
	old = e->tile_rr;
	new = (e->tile_rr + 1) & 1;

	e->tile_x[old] = e->tile_x[new];
	e->tile_y[old] = e->tile_y[new];
	e->tile_x[new] = e->position[0];
	e->tile_y[new] = e->position[1];

	if(e->tile_x[old] != e->tile_x[new] ||
	   e->tile_y[old] != e->tile_y[new])
	{
		Block *oldb = &current_map->blocks[e->tile_x[old] + e->tile_y[old] * 64];
		Block *newb = &current_map->blocks[e->tile_x[new] + e->tile_y[new] * 64];

		if(block_info[oldb->type].step_out)
			block_info[oldb->type].step_out(oldb, e);

		if(block_info[newb->type].step_in)
			block_info[newb->type].step_in(newb, e);
	}
}

Entity *
create_entity(Map *m, int type)
{
	Entity *e;
	if(type < 0)
		return NULL;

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

	entity_physics_proc(&player, delta);
	for(e = current_map->entities; e < current_map->entities + 2048; e++) {
		entity_physics_proc(e, delta);
	}
}

void
entity_physics_proc(Entity *e, float delta)
{
	int steps, i;

	if(!e->active)
		return;

	for(i = 0; i < 8; i++) {
		e->position[0] += e->speed[0] * delta / 8;
		if(!is_free(e->position)) {
			e->position[0] -= e->speed[0] * delta / 8;
			goto blocked_x;
		}
	}
blocked_x:
	steps = i;

	for(i = 0; i < 8; i++) {
		e->position[1] += e->speed[1] * delta / 8;
		if(!is_free(e->position)) {
			e->position[1] -= e->speed[1] * delta / 8;
			goto blocked_z;
		}
	}
blocked_z:
	if(i < steps)
		steps = i;

	//TODO: collision event queue
}

int 
is_free(vec2 p)
{
	int collision = 0;
	const float r = 0.4;

	float fx0 = (p[0] - r);
	float fx1 = (p[0] + r);
	float fy0 = (p[1] - r);
	float fy1 = (p[1] + r);

	int x0 = (int)floorf(fx0);
	int x1 = (int)floorf(fx1);
	int y0 = (int)floorf(fy0);
	int y1 = (int)floorf(fy1);

	if(block_info[current_map->blocks[x0 + y0 * MAP_WIDTH].type].blocked) collision = 1;
	if(block_info[current_map->blocks[x1 + y0 * MAP_WIDTH].type].blocked) collision = 1;
	if(block_info[current_map->blocks[x0 + y1 * MAP_WIDTH].type].blocked) collision = 1;
	if(block_info[current_map->blocks[x1 + y1 * MAP_WIDTH].type].blocked) collision = 1;

	return !collision;
}

void
interact(Block *block)
{
	switch(block->type) {
	case BLOCK_TYPE_VANISH:
		block->type = BLOCK_TYPE_EMPTY;
		break;
	case BLOCK_TYPE_BARS:
		block->type = BLOCK_TYPE_BARS_OPEN;
		break;
	default:
		break;
	}
}

void
transport_step_in(Block *b, Entity *e)
{
	int x, y;

	if(e->type != entity_type_player)
		return;
	
	if(b->wait)
		return;

	int mapid = find_map_config(current_map_config->transports[b->id - 1].to_map);
	int to_id = current_map_config->transports[b->id - 1].id;

	if(find_ladder(&map_tab[mapid], to_id, &x, &y)) {
		switch_level(mapid, (vec2){ x + 0.5, y + 0.5 });
		map_tab[mapid].blocks[x + y * MAP_WIDTH].wait = 1;
	}
}

void
transport_step_out(Block *block, Entity *e)
{
	if(e->type != entity_type_player)
		return;
	block->wait = 0;
}

void
switch_level(int mapid, vec2 position)
{
	change_map_requested = 1;
	change_map.mapid = mapid;
	vec2_dup(change_map.position, position);
}

int
find_map_config(const char *name)
{
	MapConfig **c = map_config_tab;
	while(*c) {
		if(strcmp((*c)->name, name) == 0)
			break;
		c++;
	}
	if(c == NULL)
		return -1;
	return c - map_config_tab;
}

void
init_maps()
{
	MapConfig **c = map_config_tab;
	while(*c) {
		MapConfig *cc = *c;
		int mapid = c - map_config_tab;

		map_tab[mapid] = (Map){0};
		memcpy(map_tab[mapid].blocks, *cc->layout, sizeof(map_tab[mapid].blocks));

		decorate_map(map_tab + mapid);

		c++;
	}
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

void 
init_entities()
{
	extern EntityDescriptor *entity_descriptor_tab[];
	EntityDescriptor **ed = entity_descriptor_tab;
	while(*ed) {
		int id = ed - entity_descriptor_tab;
		
		EntityDescriptor *e = *ed;
		update_tab[id] = e->update;
		ed++;
	}
}

int
entity_name_to_typeid(const char *name)
{
	extern EntityDescriptor *entity_descriptor_tab[];

	EntityDescriptor **ed = entity_descriptor_tab;
	while(*ed) {
		int id = ed - entity_descriptor_tab;
		EntityDescriptor *e = *ed;
		if(strcmp(e->name, name) == 0)
			return id;
		ed++;
	}
	return -1;
}
