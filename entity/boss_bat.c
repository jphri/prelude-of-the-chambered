#include <stdlib.h>
#include <stdint.h>
#include <math.h>

#include "../vecmath.h"
#include "../inc.h"

#include "enemy.h"

EntityDescriptor entity_descriptor_boss_bat = {
	.name = "boss_bat",
	.update = enemy_update,
	.use = enemy_use,
	.init = enemy_init,
};
