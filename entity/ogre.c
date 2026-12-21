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

static void
draw(Entity *e)
{
	enemy_draw(e, 10.0, 34, 0xff21A882);
}

EntityDescriptor entity_descriptor_ogre = {
	.name = "ogre",
	.use = enemy_use,
	.update = enemy_update,
	.create = ogre_create,
	.draw = draw
};
