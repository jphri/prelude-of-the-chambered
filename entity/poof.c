#include <stdlib.h>
#include <stdint.h>
#include <math.h>

#include "../vecmath.h"

#include "../inc.h"
#include "../pixel_rend.h"

static void
draw(Entity *e)
{
	static vec2 uv1, uv2;

		#define MAKE_UV(ID) \
			uv1[0] = (ID % 8) * 16.0 / 128.0; \
			uv1[1] = (ID / 8) * 16.0 / 128.0; \
			uv2[0] = uv1[0] + 16.0 / 128.0; \
			uv2[1] = uv1[1] + 16.0 / 128.0; \
			uv1[0] += 0.002; \
			uv1[1] += 0.002; \
			uv2[0] -= 0.002; \
			uv2[1] -= 0.002; \

	MAKE_UV(5);
	draw_sprite(e->position, uv1, uv2, 0xff777777);
}

static void
update(Entity *e, float delta)
{
	(void)delta;
	if(e->time > 0.50f)
		remove_entity(e);
}

EntityDescriptor entity_descriptor_poof = {
	.name = "poof",
	.update = update,
	.draw = draw,
};
