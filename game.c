#include <stdint.h>
#include <math.h>

#include "inc.h"

static float time;
static float yaw;

void
game_update(float delta)
{
	time += delta;
	yaw += delta;
}

void
game_render()
{
	float cosv = cosf(yaw);
	float sinv = sinf(yaw);

	for(int y = 0; y < HEIGHT; y++) {
		float yy = 2.0f * ((1 - y / (float)HEIGHT) - 0.5);
		float zz = -(1.0f / yy);

		if(zz < 0)
			zz *= -1.0;

		if(zz > 10.0)
			continue;

		yy *= zz;

		for(int x = 0; x < WIDTH; x++) {
			float xx = 2.0 * (x / (float)WIDTH - 0.5);
			xx *= zz;

			float xp = xx * cosv - zz * sinv;
			float zp = xx * sinv + zz * cosv;

			xp += time;
			zp += time;

			uint8_t b = 0xFF * (int)(xp * 64);
			uint8_t g = 0xFF * (int)(zp * 64);

			if(yy < 0.0)
				pixels[x + y * WIDTH] = 0xFF000000 | (g << 8) | b;
			else
			 	pixels[x + y * WIDTH] = 0xFF000000;
		}
	}
}
