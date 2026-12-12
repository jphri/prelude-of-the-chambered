#include <stdlib.h>
#include <stdint.h>
#include <math.h>

#include "../vecmath.h"
#include "../inc.h"

#include "enemy.h"

static void
boss_ogre_create(Entity *e)
{
	e->health = 10;
}

EntityDescriptor entity_descriptor_boss_ogre = {
	.name = "boss_ogre",
	.update = enemy_update,
	.use = enemy_use,
	.init = enemy_init,
	.create = boss_ogre_create,
};
