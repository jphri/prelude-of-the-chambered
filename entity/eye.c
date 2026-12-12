#include <stdlib.h>
#include <stdint.h>
#include <math.h>

#include "../vecmath.h"
#include "../inc.h"

#include "enemy.h"

static void 
eye_update(Entity *e, float delta)
{
	enemy_update_speed(e, delta, 2.0);
}

EntityDescriptor entity_descriptor_eye = {
	.name = "eye",
	.update = eye_update,
	.use = enemy_use, 
	.init = enemy_init,
};
