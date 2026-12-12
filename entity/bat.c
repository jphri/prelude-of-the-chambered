#include <stdlib.h>
#include <stdint.h>
#include <math.h>

#include "../vecmath.h"

#include "../inc.h"
#include "enemy.h"

static void
bat_create(Entity *self)
{
	self->health = 2;
}

EntityDescriptor entity_descriptor_bat = {
	.name = "bat",
	.create = bat_create,
	.update = enemy_update,
	.use = enemy_use,
	.init = enemy_init,
};
