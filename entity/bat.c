#include <stdint.h>

#include "../vecmath.h"
#include "../pixel_rend.h"

#include "../inc.h"
#include "enemy.h"

static void
bat_create(Entity *self)
{
	self->health = 2;
}

static void
bat_draw(Entity *self)
{
	enemy_draw(self, 10.0, 32, 0xff003d75);
}

EntityDescriptor entity_descriptor_bat = {
	.name = "bat",
	.create = bat_create,
	.update = enemy_update,
	.use = enemy_use,
	.draw = bat_draw,
};
