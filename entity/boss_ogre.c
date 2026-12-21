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

static void
draw(Entity *e)
{
	enemy_draw(e, 10.0, 34, 0xff00ffff);
}

EntityDescriptor entity_descriptor_boss_ogre = {
	.name = "boss_ogre",
	.update = enemy_update,
	.use = enemy_use,
	.create = boss_ogre_create,
	.draw = draw,
};
