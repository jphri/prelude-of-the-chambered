#include <assert.h>
#include <math.h>
#include <stdint.h>

#include "../vecmath.h"
#include "../inc.h"

extern MapLayout start_level_layout;

MapConfig map_config_start = {
	.name = "start",
	.title = "The Prison",
	.layout = &start_level_layout,
	.transports = {
		[0] = { "overworld", 1 },
		[1] = { "dungeon", 1 },
	},
};
