#include <assert.h>
#include <math.h>
#include <stdint.h>
#include <string.h>

#include "../vecmath.h"
#include "../inc.h"

extern MapLayout temple_level_layout;

MapConfig map_config_temple = {
	.name = "temple",
	.title = "The Temple", 
	.layout = &temple_level_layout,
	.transports = {
		[0] = { .to_map = "overworld", .id = 1 },
	}
};
