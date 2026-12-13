#include <stdlib.h>
#include <stdint.h>
#include <math.h>

#include "../vecmath.h"

#include "../inc.h"

static void
player_create(Entity *e)
{
	e->yaw = M_PI;
}

void
player_update(Entity *e, float delta)
{
	int walk = 0;
	float yaw_cosv, yaw_sinv;

	if(turn_left) {
		e->yaw += delta * 3;
	}

	if(turn_right) {
		e->yaw -= delta * 3;
	}

	yaw_cosv = cosf(e->yaw);
	yaw_sinv = sinf(e->yaw);

	e->direction[0] = 0.0 * yaw_cosv - 1.0 * yaw_sinv;
	e->direction[1] = 0.0 * yaw_sinv + 1.0 * yaw_cosv;
	vec2 left = { -e->direction[1], e->direction[0] };

	if(move_inter) {
		vec2 p;
		vec2_add_scaled(p, e->position, e->direction, 1);
		vec2_floor(p, p);

		int px = p[0];
		int py = p[1];

		interact2(e, e->map_id, px, py);
		move_inter = 0;
	}

	vec2_dup(e->speed, (vec2){ 0.0, 0.0 });
	if(move_forward) vec2_add_scaled(e->speed, e->speed, e->direction, 2.0);
	if(move_backward) vec2_sub_scaled(e->speed, e->speed, e->direction, 2.0);	
	if(move_left) vec2_add_scaled(e->speed, e->speed, left, 2.0);
	if(move_right) vec2_sub_scaled(e->speed, e->speed, left, 2.0);

	walk = move_forward || move_backward || move_left || move_right;
	if(walk) {
		e->move_time += delta;
	} else {
		e->move_time = 0;
	}
}

EntityDescriptor entity_descriptor_player = {
	.name = "player",
	.update = player_update,
	.create = player_create,
};
