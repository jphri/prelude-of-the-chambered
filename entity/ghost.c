#include <stdlib.h>
#include <stdint.h>
#include <math.h>

#include "../vecmath.h"
#include "../inc.h"

#include "enemy.h"

static void
ghost_draw(Entity *e)
{
	enemy_draw(e, 10, 38, 0xffffffff);
}

EntityDescriptor entity_descriptor_ghost = {
	.name = "ghost",
	.use = enemy_use,
	.draw = ghost_draw,
};
