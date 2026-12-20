#define WIDTH 160
#define HEIGHT 140
#define SCALE 4

#define MIN_VIEW_Z (0.1f)
#define MAX_VIEW_Z (4.5f)
#define INV_MIN_VIEW_Z (1.0f / MIN_VIEW_Z)

typedef struct Texture Texture;
typedef struct PlaneElement PlaneElement;
typedef struct Plane Plane;

struct Texture {
	int       width;
	int       height;
	const uint32_t *data;
};

struct PlaneElement {
	int  t;
	uint32_t color;
};

struct Plane {
	int xmin, ymin;
	int xmax, ymax;
	int ceil;
	PlaneElement *data;
};

void set_draw_camera(vec3 position, float yaw);

void draw_floorcast(Plane *plane, float camera_height);
void draw_wall(vec2 p1, vec2 p2, vec2 uv1, vec2 uv2, uint32_t color);
void draw_sprite(vec2 p1, vec2 uv1, vec2 uv2, uint32_t color);
void draw_sky(void);
void gfx_post(void);

uint32_t sample_texture_color(Texture *texture, vec2 uv, uint32_t color);

extern Texture floors_texture;
extern Texture walls_texture;
extern Texture sprites_texture;
extern Texture sky_texture;

extern uint32_t *pixels;
extern float    *z_buffer;
