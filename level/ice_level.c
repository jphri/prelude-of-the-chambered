#include <assert.h>
#include <math.h>
#include <stdint.h>
#include <string.h>

#include "../vecmath.h"
#include "../inc.h"

extern MapLayout ice_level_layout;

MapConfig map_config_ice = {
	.name = "ice",
	.title = "The Frost Cave", 
	.layout = &ice_level_layout,
	.transports = {
		[0] = { .to_map = "overworld", .id = 5 },
	}
};
