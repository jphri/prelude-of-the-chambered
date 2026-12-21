#include <assert.h>
#include <stdint.h>

#include "vecmath.h"

#include "inc.h"

Entity entity_list[2048];
int    __debug_entity_count;

extern EntityDescriptor *entity_descriptor_tab[];

Entity *
create_entity(int type)
{
	int i;

	if(type < 0)
		return NULL;

	for(i = 0; i < 2048; i++) {
		if(!entity_list[i].active)
			break;
	}
	if(i == 2048)
		return NULL;

	Entity *e = entity_list + i;
	*e = (Entity){0};
	e->active = 1;
	e->type = type;

	if(e->type >= 0) {
		EntityDescriptor *d = entity_descriptor_tab[type];
		if(d->create)
			d->create(e);
	}
	
	__debug_entity_count++;
	return e;
}

void
remove_entity(Entity *e)
{
	assert(e->active != 0);
	e->active = 0;
	__debug_entity_count--;
}
