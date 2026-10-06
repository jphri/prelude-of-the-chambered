#include <assert.h>
#include <math.h>
#include <stdint.h>

#include "vecmath.h"
#include "inc.h"

extern Map dungeon_level_layout;
Map dungeon_level;

void
dungeon_map_init(void)
{
	dungeon_level = dungeon_level_layout;
	for(int i = 0; i < 64 * 64; i++) {
		int x = i % 64;
		int y = i / 64;
		int xx, yy;
		Entity *e;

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
			e = create_entity(&start_map, ENTITY_BAT);
			vec2_dup(e->position, (vec2){ x + 0.5, y + 0.5 });
			break;
		default:
			break;
		}
	}
}

