#include <assert.h>
#include <math.h>
#include <stdint.h>

#include "vecmath.h"
#include "inc.h"

extern Map start_level_layout;
Map start_map;

static void create_entity(Map *m, int type, vec2 position);

void
start_map_init(void)
{
	start_map = start_level_layout;
	for(int i = 0; i < 64 * 64; i++) {
		int x = i % 64;
		int y = i / 64;
		int xx, yy;
		const float r = 0.4;
		switch(start_map.blocks[i].type) {
		case BLOCK_TYPE_TORCH:
			#define TEST(X, Y) \
				(xx = x - X, yy = y - Y), xx >= 0 && xx < 64 && yy >= 0 && yy < HEIGHT && start_map.blocks[xx + yy * 64].type == BLOCK_TYPE_WALL

			if(TEST(-1, 0)) {
				start_map.blocks[i].offset[0] =  r;
				break;
			}

			if(TEST( 1, 0)) {
				start_map.blocks[i].offset[0] = -r;
				break;
			}

			if(TEST(0, -1)) {
				start_map.blocks[i].offset[1] =  r;
				break;
			}

			if(TEST(0,  1)) {
				start_map.blocks[i].offset[1] = -r;
				break;
			}
			
			break;
		case BLOCK_TYPE_SPAWN:
			start_map.spawn[0] = x + 0.5;
			start_map.spawn[1] = y + 0.5;
			break;
		case BLOCK_TYPE_SPAWN_BAT:
			create_entity(&start_map, ENTITY_BAT, (vec2){ x + 0.5, y + 0.5 });
			break;
		default:
			break;
		}
	}
}

void
create_entity(Map *m, int type, vec2 position)
{
	Entity *e;
	for(e = m->entities; e < m->entities + 2048; e++) {
		if(!e->active)
			break;
	}
	assert(e < m->entities + 2048);
	printf("Created!\n");

	memset(e, 0, sizeof(*e));
	e->active = 1;
	vec2_dup(e->position, position);
	e->type = type;
}
