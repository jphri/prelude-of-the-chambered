#include <assert.h>
#include <math.h>
#include <stdint.h>

#include "vecmath.h"
#include "inc.h"

extern Map dungeon_level_layout;
Map dungeon_map;

void
dungeon_map_init(void)
{
	dungeon_map = dungeon_level_layout;
	decorate_map(&dungeon_map);

	dungeon_map.transports[0].next_map = &start_map;
	dungeon_map.transports[0].id       = 2;
	dungeon_map.transports[0].yaw      = 0;
}

