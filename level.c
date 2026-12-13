#include <stdint.h>

#include "vecmath.h"
#include "inc.h"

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

