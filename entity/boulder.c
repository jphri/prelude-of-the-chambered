#include <stdlib.h>
#include <stdint.h>
#include <math.h>

#include "../vecmath.h"

#include "../inc.h"

static int entity_player_type;

static void
create(Entity *e)
{
	e->bounce = 0.3;
}

static void
init(void)
{
	entity_player_type = entity_name_to_typeid("player");
}

static void
update(Entity *e, float delta)
{
	(void)delta;
	vec2_sub_scaled(e->speed, e->speed, e->speed, 0.004);
}

static void
use(Entity *target, Entity *source)
{
	if(source->type == entity_player_type) {
		vec2_mul(target->speed, source->direction, (vec2){ 5.0, 5.0 });
	}
}

EntityDescriptor entity_descriptor_boulder = {
	.name = "boulder",
	.use = use,
	.update = update,
	.create = create,
	.init   = init,
};
