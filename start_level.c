#include <math.h>
#include <stdint.h>

#include "vecmath.h"
#include "inc.h"

static Map start_map_layout = {
	.width = 5, .height = 5,
	.entities = {
		{
			.active = 1,
			.type = ENTITY_BAT,
			.position = { 2.0, 2.0 }
		}
	},
	.blocks = {
		[0 + 0 * 5] = { .type = BLOCK_TYPE_WALL },
		[1 + 0 * 5] = { .type = BLOCK_TYPE_WALL },
		[2 + 0 * 5] = { .type = BLOCK_TYPE_WALL },
		[3 + 0 * 5] = { .type = BLOCK_TYPE_WALL },
		[4 + 0 * 5] = { .type = BLOCK_TYPE_WALL },

		[0 + 1 * 5] = { .type = BLOCK_TYPE_WALL },
		[0 + 2 * 5] = { .type = BLOCK_TYPE_WALL },
		[0 + 3 * 5] = { .type = BLOCK_TYPE_WALL },
		[0 + 4 * 5] = { .type = BLOCK_TYPE_WALL },

		[4 + 1 * 5] = { .type = BLOCK_TYPE_WALL },
		[4 + 2 * 5] = { .type = BLOCK_TYPE_WALL },
		[4 + 3 * 5] = { .type = BLOCK_TYPE_WALL },
		[4 + 4 * 5] = { .type = BLOCK_TYPE_WALL },
		
		[1 + 4 * 5] = { .type = BLOCK_TYPE_WALL },
		[2 + 4 * 5] = { .type = BLOCK_TYPE_WALL },
		[3 + 4 * 5] = { .type = BLOCK_TYPE_WALL },

		[2 + 2 * 5] = { .type = BLOCK_TYPE_WATER },
	}
};

Map start_map;

void
start_map_init(void)
{
	start_map = start_map_layout;
}
