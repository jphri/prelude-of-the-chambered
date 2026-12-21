#include <stdlib.h>
#include <stdint.h>
#include <math.h>

#include "../vecmath.h"
#include "../inc.h"

#include "enemy.h"

static void
ghost_draw(Entity *e)
{
	enemy_draw(e, 10, 38, 0xff00ffff);
}

EntityDescriptor entity_descriptor_boss_ghost = {
	.name = "boss_ghost",
	.use = enemy_use,
	.update = enemy_update,
	.draw = ghost_draw,
};
