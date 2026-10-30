#include <stdint.h>

#include "vecmath.h"
#include "inc.h"

int
find_ladder(Map *map, int id, int *xout, int *yout)
{
	for(int y = 0; y < 64; y++) 
		for(int x = 0; x < 64; x++) {
			Block *b = map->blocks + (x + y * 64);
			if(b->id == id && (b->type == BLOCK_TYPE_LADDER || b->type == BLOCK_TYPE_LADDER_UPPER)) {
				*xout = x;
				*yout = y;
				return 1;
			}
		}
	return 0;
}

void
decorate_map(Map *m)
{
	for(int i = 0; i < 64 * 64; i++) {
		int x = i % 64;
		int y = i / 64;
		int xx, yy;
		Entity *e;

		const float r = 0.4;
		switch(m->blocks[i].type) {
		case BLOCK_TYPE_TORCH:
			#define TEST(X, Y) \
				(xx = x - X, yy = y - Y), xx >= 0 && xx < 64 && yy >= 0 && yy < HEIGHT && m->blocks[xx + yy * 64].type == BLOCK_TYPE_WALL

			if(TEST(-1, 0)) {
				m->blocks[i].offset[0] =  r;
				break;
			}

			if(TEST( 1, 0)) {
				m->blocks[i].offset[0] = -r;
				break;
			}

			if(TEST(0, -1)) {
				m->blocks[i].offset[1] =  r;
				break;
			}

			if(TEST(0,  1)) {
				m->blocks[i].offset[1] = -r;
				break;
			}

			#undef TEST
			
			break;
		case BLOCK_TYPE_DOOR:
		case BLOCK_TYPE_LOCKED_DOOR:
			m->blocks[i].vertical =
				m->blocks[i - 64].type == BLOCK_TYPE_WALL &&
				m->blocks[i + 64].type == BLOCK_TYPE_WALL;
			break;
		case BLOCK_TYPE_SPAWN:
			m->spawn[0] = x + 0.5;
			m->spawn[1] = y + 0.5;
			break;
		case BLOCK_TYPE_SPAWN_BAT:
			e = create_entity(m, ENTITY_BAT);
			vec2_dup(e->position, (vec2){ x + 0.5, y + 0.5 });
			break;
		case BLOCK_TYPE_SPAWN_BAT_BOSS:
			e = create_entity(m, ENTITY_BAT_BOSS);
			vec2_dup(e->position, (vec2){ x + 0.5, y + 0.5 });
			break;
		case BLOCK_TYPE_SPAWN_BOULDER:
			e = create_entity(m, ENTITY_BOULDER);
			vec2_dup(e->position, (vec2){ x + 0.5, y + 0.5 });
			break;
		case BLOCK_TYPE_SPAWN_EYE:
			e = create_entity(m, ENTITY_EYE);
			vec2_dup(e->position, (vec2){ x + 0.5, y + 0.5 });
			break;
		case BLOCK_TYPE_SPAWN_OGRE:
			e = create_entity(m, ENTITY_OGRE);
			vec2_dup(e->position, (vec2){ x + 0.5, y + 0.5 });
			break;
		case BLOCK_TYPE_SPAWN_GHOST:
			e = create_entity(m, ENTITY_GHOST);
			vec2_dup(e->position, (vec2){ x + 0.5, y + 0.5 });
			break;
		case BLOCK_TYPE_SPAWN_EYE_BOSS:
			e = create_entity(m, ENTITY_EYE_BOSS);
			vec2_dup(e->position, (vec2){ x + 0.5, y + 0.5 });
			m->blocks[i].type = BLOCK_TYPE_ICE;
			break;
		case BLOCK_TYPE_SPAWN_OGRE_BOSS:
			e = create_entity(m, ENTITY_OGRE_BOSS);
			vec2_dup(e->position, (vec2){ x + 0.5, y + 0.5 });
			break;
		case BLOCK_TYPE_SPAWN_GHOST_BOSS:
			e = create_entity(m, ENTITY_GHOST_BOSS);
			vec2_dup(e->position, (vec2){ x + 0.5, y + 0.5 });
			break;
		default:
			break;
		}
	}
}
