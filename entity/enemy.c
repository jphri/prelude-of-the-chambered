#include <stdint.h>
#include <stdlib.h>

#include "../vecmath.h"
#include "../inc.h"
#include "../pixel_rend.h"

static int entity_type_poof;
static int entity_type_player;

static void hurt(Entity *self);

void
enemy_link()
{
	entity_type_poof = entity_name_to_typeid("poof");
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
enemy_draw(Entity *self, float fps, int id, uint32_t color)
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

	MAKE_UV((id + (int)(self->time * fps) % 2));

	if(self->hurt_time > 0)
		color = 0xff0000ff;

	draw_sprite(self->position, uv1, uv2, color);
}

void
hurt(Entity *self)
{
	if(self->hurt_time > 0)
		return;

	self->health --;
	self->hurt_time += 0.25;
	if(self->health <= 0) {
		Entity *e = create_entity(entity_type_poof);
		if(e) {
			e->map_id = self->map_id;
			vec2_dup(e->position, self->position);
		}
		remove_entity(self);
	}
}


