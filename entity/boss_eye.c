#include <stdlib.h>
#include <stdint.h>
#include <math.h>

#include "../vecmath.h"
#include "../inc.h"

#include "enemy.h"

static void
boss_eye_create(Entity *e)
{
	e->health = 10;
}

static void
eye_update(Entity *e, float delta)
{
	enemy_update_speed(e, delta, 2.0);
}

EntityDescriptor entity_descriptor_boss_eye = {
	.name = "boss_eye",
	.create = boss_eye_create,
	.update = eye_update,
	.use = enemy_use,
	.init = enemy_init,
};
