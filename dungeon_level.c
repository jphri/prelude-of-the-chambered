#include <assert.h>
#include <math.h>
#include <stdint.h>
#include <string.h>

#include "vecmath.h"
#include "inc.h"

extern MapLayout dungeon_level_layout;
Map dungeon_map;

void
dungeon_map_init(void)
{
	memset(&dungeon_map, 0, sizeof(dungeon_map));
	memcpy(dungeon_map.blocks, dungeon_level_layout, sizeof(dungeon_level_layout));
	decorate_map(&dungeon_map);

	dungeon_map.transports[0].next_map = &start_map;
	dungeon_map.transports[0].id       = 2;
	dungeon_map.transports[0].yaw      = 0;
}

