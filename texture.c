#include <stdint.h>

#include "vecmath.h"

#include "inc.h"
#include "pixel_rend.h"

extern const uint32_t floors_texture_data[];
extern const uint32_t walls_texture_data[];
extern const uint32_t sprites_texture_data[];
extern const uint32_t sky_texture_data[];

Texture floors_texture = {
	.width = 128,
	.height = 128,
	.data = floors_texture_data,
};

Texture walls_texture = {
	.width = 128, 
	.height = 128,
	.data = walls_texture_data,
};

Texture sprites_texture = {
	.width = 128, 
	.height = 128,
	.data = sprites_texture_data,
};

Texture sky_texture = {
	.width = 512,
	.height = 64,
	.data = sky_texture_data,
};

static uint32_t 
sample_texture(Texture *texture, vec2 uv)
{
	vec2 _uv;
	unsigned int x, y;

	vec2_dup(_uv, uv);
	vec2_sub(_uv, _uv, (vec2){ floorf(_uv[0]), floorf(_uv[1]) });
	vec2_mul(_uv, _uv, (vec2){ texture->width, texture->height });

	x = _uv[0];
	y = _uv[1];

	return texture->data[x + y * texture->width];
}

uint32_t 
sample_texture_color(Texture *texture, vec2 uv, uint32_t color)
{
	uint32_t sample = sample_texture(texture, uv);

	if(sample == 0xFFFF00FF)
		return sample;

	sample = 
		((((sample >> 24) & 0xFF) * ((color >> 24) & 0xFF)) >> 8) << 24 |
		((((sample >> 16) & 0xFF) * ((color >> 16) & 0xFF)) >> 8) << 16 |
		((((sample >>  8) & 0xFF) * ((color >>  8) & 0xFF)) >> 8) <<  8 |
		((((sample >>  0) & 0xFF) * ((color >>  0) & 0xFF)) >> 8) <<  0 ;

	return sample;
}
