#define WIDTH 200
#define HEIGHT 150
#define SCALE 4

enum {
	BLOCK_TYPE_FLOOR = 1 << 0,
	BLOCK_TYPE_WALL  = 1 << 1
};

enum {
	BLOCK_NULL,
	BLOCK_WATER,
	BLOCK_BARS,
	BLOCK_SIMPLE_WALL,
};

typedef struct {
	int       width;
	int       height;
	uint32_t *data;
} Texture;

void textures_init(void);

uint32_t sample_texture(Texture *texture, vec2 uv);
uint32_t sample_texture_color(Texture *texture, vec2 uv, uint32_t color);

extern uint32_t *pixels;
extern float    *z_buffer;
extern int move_forward, move_backward, turn_left, turn_right, move_left, move_right;

extern vec3 player_pos;
extern vec3 player_direction;
extern float player_yaw;
extern float walk_time;

extern uint32_t *map_blocks;
extern uint32_t  map_width;
extern uint32_t  map_height;

extern float time;

extern Texture floors_texture;
extern Texture walls_texture;
extern Texture sprites_texture;
extern Texture sky_texture;
