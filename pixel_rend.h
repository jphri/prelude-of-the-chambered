#define WIDTH 200
#define HEIGHT 150
#define SCALE 5

#define MIN_VIEW_Z (0.1)
#define MAX_VIEW_Z (4.5)
#define INV_MIN_VIEW_Z (1.0 / MIN_VIEW_Z)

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

void draw_floorcast(Plane *plane, float camera_height);
void draw_wall(vec2 p1, vec2 p2, vec2 uv1, vec2 uv2, uint32_t color);
void draw_sprite(vec2 p1, vec2 uv1, vec2 uv2, uint32_t color);
void draw_sky(void);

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
