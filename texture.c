#include <stdint.h>

#define STB_IMAGE_IMPLEMENTATION
#include "stb_image.h"

#include "vecmath.h"
#include "inc.h"

Texture floors_texture = {
	.width = 128,
	.height = 128,
};

Texture walls_texture = {
	.width = 128, 
	.height = 128
};

Texture sprites_texture = {
	.width = 128, 
	.height = 128
};

Texture sky_texture = {
	.width = 512,
	.height = 64
};

static uint32_t *load_texture(const char *path);

void
textures_init()
{
	floors_texture.data = load_texture("textures/floors.png");
	walls_texture.data = load_texture("textures/walls.png");
	sprites_texture.data = load_texture("textures/sprites.png");
	sky_texture.data = load_texture("textures/sky.png");
}

uint32_t *
load_texture(const char *path)
{
	unsigned char *tex_data;
	int w, h;

	tex_data = stbi_load(path, &w, &h, NULL, 4);
	if(!tex_data) {
		fprintf(stderr, "cannot open file: %s\n", path);
		exit(EXIT_FAILURE);
	}

	return (uint32_t*)tex_data;
}

uint32_t 
sample_texture(Texture *texture, vec2 uv)
{
	vec2 _uv;
	unsigned int x, y;

	vec2_dup(_uv, uv);
	vec2_mul(_uv, _uv, (vec2){ texture->width, texture->height });

	/* this assumes texture size is a power of 2 */
	x = (unsigned int)_uv[0] & (texture->width - 1);
	y = (unsigned int)_uv[1] & (texture->height - 1);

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
