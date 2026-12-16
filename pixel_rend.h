#define WIDTH 200
#define HEIGHT 150
#define SCALE 5

#define MIN_VIEW_Z (0.1)
#define MAX_VIEW_Z (3.5)
#define INV_MIN_VIEW_Z (1.0 / MIN_VIEW_Z)

typedef struct Texture Texture;

struct Texture {
	int       width;
	int       height;
	const uint32_t *data;
};

void draw_wall(vec2 p1, vec2 p2, vec2 uv1, vec2 uv2, uint32_t color);
void draw_sprite(vec2 p1, vec2 uv1, vec2 uv2, uint32_t color);

uint32_t sample_texture_color(Texture *texture, vec2 uv, uint32_t color);

extern mat4 view;
extern mat4 floorcast_view;
extern float camera_yaw;
extern float camera_height;

extern Texture floors_texture;
extern Texture walls_texture;
extern Texture sprites_texture;
extern Texture sky_texture;

extern uint32_t *pixels;
extern float    *z_buffer;
