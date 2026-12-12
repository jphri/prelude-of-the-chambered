#include <stdlib.h>
#include <stdint.h>
#include <math.h>

#include "../vecmath.h"
#include "../inc.h"

#include "enemy.h"

static void
ogre_create(Entity *e)
{
	e->health = 4;
}

EntityDescriptor entity_descriptor_ogre = {
	.name = "ogre",
	.use = enemy_use,
	.init = enemy_init,
	.update = enemy_update,
	.create = ogre_create,
};
