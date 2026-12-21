#include <stdlib.h>
#include <stdint.h>
#include <math.h>

#include "../vecmath.h"
#include "../inc.h"
#include "../pixel_rend.h"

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
	e->move_time += delta;
	while(e->move_time > 1.0/60.0) {
		vec2_sub_scaled(e->speed, e->speed, e->speed, 0.04);
		e->move_time -= 1.0 / 60.0;
	}

	float s = vec2_dot(e->speed, e->speed);
	if(s > 12.5)
		s = 12.5;
	e->moved += s * delta;
}

static void
use(Entity *target, Entity *source)
{
	if(source->type == entity_player_type) {
		vec2_mul(target->speed, source->direction, (vec2){ 5.0, 5.0 });
	}
}

static void
draw(Entity *self)
{
	vec2 uv1, uv2;
		#define MAKE_UV(ID) \
			uv1[0] = (ID % 8) * 16.0 / 128.0; \
			uv1[1] = (ID / 8) * 16.0 / 128.0; \
			uv2[0] = uv1[0] + 16.0 / 128.0; \
			uv2[1] = uv1[1] + 16.0 / 128.0; \
			uv1[0] += 0.002; \
			uv1[1] += 0.002; \
			uv2[0] -= 0.002; \
			uv2[1] -= 0.002; \

	MAKE_UV((8 + (int)(self->moved * 5.0) % 2));

	draw_sprite(self->position, uv1, uv2, 0xff93A2AF);
}

EntityDescriptor entity_descriptor_boulder = {
	.name = "boulder",
	.use = use,
	.update = update,
	.create = create,
	.init   = init,
	.draw = draw,
};
