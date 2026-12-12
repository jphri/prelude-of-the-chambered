#include <stdlib.h>
#include <stdint.h>
#include <math.h>

#include "../vecmath.h"
#include "../inc.h"

#include "enemy.h"

#define SPEED 2.0

static void 
eye_update(Entity *e, float delta)
{
	e->move_time += delta;
	if(e->move_time > 1.0 / 1.5) {

		e->move_time = 0;
		e->speed[0] = rand() - RAND_MAX / 2;
		e->speed[1] = rand() - RAND_MAX / 2;

		vec2_normalize(e->speed, e->speed);
		vec2_mul(e->speed, e->speed, (vec2){ SPEED, SPEED });
	}
}

EntityDescriptor entity_descriptor_eye = {
	.name = "eye",
	.update = eye_update,
	.use = enemy_use, 
	.init = enemy_init,
};
