#include <assert.h>
#include <math.h>
#include <stdint.h>

#include "vecmath.h"
#include "inc.h"

extern Map start_level_layout;
Map start_map;

void
start_map_init(void)
{
	start_map = start_level_layout;
	decorate_map(&start_map);
}

