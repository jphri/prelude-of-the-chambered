#include <stdint.h>

#define STB_IMAGE_IMPLEMENTATION
#include "stb_image.h"

uint32_t *floors_texture;
uint32_t *walls_texture;

static uint32_t *load_texture(const char *path);

void
textures_init()
{
	floors_texture = load_texture("textures/floors.png");
	walls_texture = load_texture("textures/walls.png");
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
