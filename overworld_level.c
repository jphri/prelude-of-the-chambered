#include <assert.h>
#include <math.h>
#include <stdint.h>

#include "vecmath.h"
#include "inc.h"

extern MapLayout overworld_level_layout;
Map overworld_map;

void
overworld_map_init(void)
{
	overworld_map = (Map){0};
	memcpy(overworld_map.blocks, overworld_level_layout, sizeof(overworld_level_layout));
	decorate_map(&overworld_map);

	overworld_map.transports[0].next_map = &start_map;
	overworld_map.transports[0].id       = 1;
}

