#include <assert.h>
#include <math.h>
#include <stdint.h>
#include <string.h>

#include "../vecmath.h"
#include "../inc.h"

extern MapLayout dungeon_level_layout;

MapConfig map_config_dungeon = {
	.name = "dungeon",
	.title = "The Dungeon", 
	.layout = &dungeon_level_layout,
	.transports = {
		[0] = { .to_map = "start", .id = 2 },
	}
};
