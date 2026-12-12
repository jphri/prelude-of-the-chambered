#include <stdlib.h>
#include <stdint.h>
#include <math.h>

#include "../vecmath.h"
#include "../inc.h"

#include "enemy.h"

EntityDescriptor entity_descriptor_boss_ghost = {
	.name = "boss_ghost",
	.use = enemy_use,
	.init = enemy_init,
	.update = enemy_update,
};
