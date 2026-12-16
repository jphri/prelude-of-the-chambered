struct Texture {
	int       width;
	int       height;
	const uint32_t *data;
};

uint32_t sample_texture_color(Texture *texture, vec2 uv, uint32_t color);

extern Texture floors_texture;
extern Texture walls_texture;
extern Texture sprites_texture;
extern Texture sky_texture;

extern uint32_t *pixels;
extern float    *z_buffer;
