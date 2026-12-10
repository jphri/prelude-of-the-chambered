#include <assert.h>
#include <math.h>
#include <stdint.h>
#include <string.h>

#include "../vecmath.h"
#include "../inc.h"

extern MapLayout crypt_level_layout;

MapConfig map_config_crypt = {
	.name = "crypt",
	.title = "The Crypt", 
	.layout = &crypt_level_layout,
	.transports = {
		[0] = { .to_map = "overworld", .id = 1 },
	}
};
