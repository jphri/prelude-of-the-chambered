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
	decorate_map(&dungeon_level);
}

