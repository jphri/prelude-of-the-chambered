#include <assert.h>
#include <math.h>
#include <stdint.h>

#include "../vecmath.h"
#include "../inc.h"

extern MapLayout overworld_level_layout;

MapConfig map_config_overworld = {
	.name = "overworld", 
	.title = "Overworld",
	.layout = &overworld_level_layout,
	.transports = {
		[0] = { .to_map = "start", 1 },
		[1] = { .to_map = "crypt", 1 },
		[2] = { .to_map = "temple", 1 },
		[4] = { .to_map = "ice", 1 },
	},
};
