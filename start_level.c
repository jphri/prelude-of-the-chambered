#include <assert.h>
#include <math.h>
#include <stdint.h>

#include "vecmath.h"
#include "inc.h"

extern MapLayout start_level_layout;
Map start_map;

void
start_map_init(void)
{
	start_map = (Map){0};
	memcpy(start_map.blocks, start_level_layout, sizeof(start_level_layout));
	decorate_map(&start_map);

	start_map.transports[0].next_map = &overworld_map;
	start_map.transports[0].id       = 1;

	start_map.transports[1].next_map = &dungeon_map;
	start_map.transports[1].id       = 1;
}

