#define WIDTH 200
#define HEIGHT 150
#define SCALE 4

typedef struct {
	enum {
		BLOCK_TYPE_EMPTY,
		BLOCK_TYPE_WATER,
		BLOCK_TYPE_WALL,
		BLOCK_TYPE_BARS,
	} type;
} Block;

typedef struct {
	enum {
		ENTITY_BAT,
	} type;

	int active;
	float time;
	float move_time;
	vec2 position, speed;
} Entity;

typedef struct {
	int width, height;
	Entity entities[2048];
	Block blocks[];
} Map;

typedef struct {
	int       width;
	int       height;
	uint32_t *data;
} Texture;

void textures_init(void);
uint32_t sample_texture(Texture *texture, vec2 uv);
uint32_t sample_texture_color(Texture *texture, vec2 uv, uint32_t color);

void start_map_init(void);

extern uint32_t *pixels;
extern float    *z_buffer;
extern int move_forward, move_backward, turn_left, turn_right, move_left, move_right;

extern vec3 player_pos;
extern vec3 player_direction;
extern float player_yaw;
extern float walk_time;

extern Map *current_map;

extern float time;

extern Texture floors_texture;
extern Texture walls_texture;
extern Texture sprites_texture;
extern Texture sky_texture;

extern Map start_map;
