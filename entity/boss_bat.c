#include <stdlib.h>
#include <stdint.h>
#include <math.h>

#include "../vecmath.h"
#include "../inc.h"

#include "enemy.h"

static void
boss_bat_create(Entity *e)
{
	e->health = 5;
}

static void
boss_bat_draw(Entity *self)
{
	enemy_draw(self, 10.0, 32, 0xff00ffff);
}

EntityDescriptor entity_descriptor_boss_bat = {
	.name = "boss_bat",
	.create = boss_bat_create,
	.update = enemy_update,
	.use = enemy_use,
	.draw = boss_bat_draw,
};
