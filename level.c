#include <stdint.h>

#include "vecmath.h"
#include "inc.h"

static int entity_type_bat;
static int entity_type_bat_boss;
static int entity_type_boulder;
static int entity_type_eye;
static int entity_type_eye_boss;
static int entity_type_ogre;
static int entity_type_ogre_boss;
static int entity_type_ghost;
static int entity_type_ghost_boss;

static int init_types;

static int get_block(Map *map, int x, int y);

int
find_ladder(Map *map, int id, int *xout, int *yout)
{
	for(int y = 0; y < 64; y++) 
		for(int x = 0; x < 64; x++) {
			Block *b = map->blocks + (x + y * 64);
			if(b->id == id && (b->type == BLOCK_TYPE_LADDER || b->type == BLOCK_TYPE_LADDER_UPPER)) {
				*xout = x;
				*yout = y;
				return 1;
			}
		}
	return 0;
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
	if(*c == NULL)
		return -1;
	return c - map_config_tab;
}

void
decorate_map(Map *m)
{
	if(!init_types) {
		init_types = 1;

		entity_type_bat        = entity_name_to_typeid("bat");
		entity_type_bat_boss   = entity_name_to_typeid("boss_bat");
		entity_type_boulder    = entity_name_to_typeid("boulder");
		entity_type_eye        = entity_name_to_typeid("eye");
		entity_type_eye_boss   = entity_name_to_typeid("boss_eye");
		entity_type_ogre       = entity_name_to_typeid("ogre");
		entity_type_ogre_boss  = entity_name_to_typeid("boss_ogre");
		entity_type_ghost      = entity_name_to_typeid("ghost");
		entity_type_ghost_boss = entity_name_to_typeid("boss_ghost");
	}

	for(int i = 0; i < 64 * 64; i++) {
		int x = i % 64;
		int y = i / 64;
		int xx, yy;
		Entity *e;

		const float r = 0.4;
		switch(m->blocks[i].type) {
		case BLOCK_TYPE_TORCH:
			#define TEST(X, Y) \
				(xx = x - X, yy = y - Y), xx >= 0 && xx < 64 && yy >= 0 && yy < HEIGHT && m->blocks[xx + yy * 64].type == BLOCK_TYPE_WALL

			if(TEST(-1, 0)) {
				m->blocks[i].offset[0] =  r * 127;
				break;
			}

			if(TEST( 1, 0)) {
				m->blocks[i].offset[0] = -r * 127;
				break;
			}

			if(TEST(0, -1)) {
				m->blocks[i].offset[1] =  r * 127;
				break;
			}

			if(TEST(0,  1)) {
				m->blocks[i].offset[1] = -r * 127;
				break;
			}

			#undef TEST
			
			break;
		case BLOCK_TYPE_DOOR:
		case BLOCK_TYPE_LOCKED_DOOR:
			m->blocks[i].vertical =
				get_block(m, x, y - 1) == BLOCK_TYPE_WALL &&
				get_block(m, x, y + 1) == BLOCK_TYPE_WALL;
			break;
		case BLOCK_TYPE_SPAWN:
			m->spawn[0] = x + 0.5;
			m->spawn[1] = y + 0.5;
			break;
		case BLOCK_TYPE_SPAWN_BAT:
			if((e = create_entity(entity_type_bat))) {
				e->map_id = m - map_tab;
				vec2_dup(e->position, (vec2){ x + 0.5, y + 0.5 });
			}
			break;
		case BLOCK_TYPE_SPAWN_BAT_BOSS:
			if((e = create_entity(entity_type_bat_boss))) {
				e->map_id = m - map_tab;
				vec2_dup(e->position, (vec2){ x + 0.5, y + 0.5 });
			}
			break;
		case BLOCK_TYPE_SPAWN_BOULDER:
			if((e = create_entity(entity_type_boulder))) {
				e->map_id = m - map_tab;
				vec2_dup(e->position, (vec2){ x + 0.5, y + 0.5 });
			}
			break;
		case BLOCK_TYPE_SPAWN_EYE:
			if((e = create_entity(entity_type_eye))) {
				e->map_id = m - map_tab;
				vec2_dup(e->position, (vec2){ x + 0.5, y + 0.5 });
			}
			break;
		case BLOCK_TYPE_SPAWN_OGRE:
			if((e = create_entity(entity_type_ogre))) {
				e->map_id = m - map_tab;
				vec2_dup(e->position, (vec2){ x + 0.5, y + 0.5 });
			}
			break;
		case BLOCK_TYPE_SPAWN_GHOST:
			if((e = create_entity(entity_type_ghost))) {
				e->map_id = m - map_tab;
				vec2_dup(e->position, (vec2){ x + 0.5, y + 0.5 });
			}
			break;
		case BLOCK_TYPE_SPAWN_EYE_BOSS:
			if((e = create_entity(entity_type_eye_boss))) {
				e->map_id = m - map_tab;
				vec2_dup(e->position, (vec2){ x + 0.5, y + 0.5 });
			}
			m->blocks[i].type = BLOCK_TYPE_ICE;
			break;
		case BLOCK_TYPE_SPAWN_OGRE_BOSS:
			if(((e = create_entity(entity_type_ogre_boss)))) {
				e->map_id = m - map_tab;
				vec2_dup(e->position, (vec2){ x + 0.5, y + 0.5 });
			}
			break;
		case BLOCK_TYPE_SPAWN_GHOST_BOSS:
			if(((e = create_entity(entity_type_ghost_boss)))) {
				e->map_id = m - map_tab;
				vec2_dup(e->position, (vec2){ x + 0.5, y + 0.5 });
			}
			break;
		default:
			break;
		}
	}
}

static int
get_block(Map *m, int x, int y)
{
	if(x < 0 || x >= MAP_WIDTH || y < 0 || y >= MAP_HEIGHT)
		return BLOCK_TYPE_EMPTY;
	return m->blocks[x + y * MAP_WIDTH].type;
}

void
level_spawn_entity(const char *entity_name, const char *map_name, int x, int y)
{
	Entity *e;
	int typeid = entity_name_to_typeid(entity_name);
	int mapid  = find_map_config(map_name);

	if (typeid < 0 || mapid < 0) {
		return;
	}

	if((e = create_entity(typeid))) {
		e->map_id = mapid;
		e->position[0] = (float)x + 0.5;
		e->position[1] = (float)y + 0.5;
	}
}
