#include <stdint.h>
#include <stdlib.h>

#include "../vecmath.h"
#include "../inc.h"

static int entity_type_player;

static void hurt(Entity *self);

void
enemy_init()
{
	static int init;
	if(init)
		return;
	init = 1;

	entity_type_player = entity_name_to_typeid("player");
}

void
enemy_update_speed(Entity *e, float delta, float speed)
{
	e->move_time += delta;
	if(e->hurt_time > 0)
		e->hurt_time -= delta;

	if(e->move_time > 1.0) {

		e->move_time = 0;
		e->speed[0] = rand() - RAND_MAX / 2;
		e->speed[1] = rand() - RAND_MAX / 2;

		vec2_normalize(e->speed, e->speed);
		vec2_mul(e->speed, e->speed, (vec2){ speed, speed });
	}
}

void
enemy_update(Entity *e, float delta)
{
	enemy_update_speed(e, delta, 0.5);
}

void
enemy_use(Entity *target, Entity *source)
{
	if(source->type != entity_type_player)
		return;
	hurt(target);
}

void
hurt(Entity *self)
{
	if(self->hurt_time > 0)
		return;

	self->health --;
	self->hurt_time += 0.25;
	if(self->health <= 0)
		remove_entity(self);
}

