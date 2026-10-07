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

	dungeon_map.blocks[22 + 32 * 64].transp = (struct Transport) {
		.next_map = &start_map,
		.position = { 22, 33 },
		.yaw = M_PI,
	};
}

