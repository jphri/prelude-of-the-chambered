#include <assert.h>
#include <math.h>
#include <stdint.h>

#include "vecmath.h"
#include "inc.h"

extern Map overworld_level_layout;
Map overworld_map;

void
overworld_map_init(void)
{
	overworld_map = overworld_level_layout;
	decorate_map(&overworld_map);

	overworld_map.blocks[27 + 17 * 64].transp = (struct Transport) {
		.next_map = &start_map,
		.position = { 28, 30 },
		.yaw = 0
	};
}

