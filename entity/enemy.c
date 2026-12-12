#include <stdint.h>

#include "../vecmath.h"
#include "../inc.h"

static int entity_type_player;

void
enemy_init()
{
	static int init;
	if(init)
		return;

	entity_type_player = entity_name_to_typeid("player");
}

void
enemy_use(Entity *target, Entity *source)
{
	if(source->type != entity_type_player)
		return;
	remove_entity(target);
}
