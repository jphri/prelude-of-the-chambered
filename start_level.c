#include <assert.h>
#include <math.h>
#include <stdint.h>

#include "vecmath.h"
#include "inc.h"

extern Map start_level_layout;
Map start_map;

void
start_map_init(void)
{
	start_map = start_level_layout;
	decorate_map(&start_map);

	start_map.blocks[22 + 34 * 64].transp = (struct Transport) {
		.next_map = &dungeon_map,
		.position = { 22, 34 },
		.yaw = 0
	};

	start_map.blocks[28 + 31 * 64].transp = (struct Transport) {
		.next_map = &overworld_map,
		.position = { 27, 18 },
		.yaw = 0
	};
}

