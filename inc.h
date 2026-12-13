#define WIDTH 200
#define HEIGHT 150
#define SCALE 5

#define MAP_WIDTH 64
#define MAP_HEIGHT 64

typedef struct Map Map;
typedef struct Block Block;
typedef struct Entity Entity;
typedef struct Level Level;
typedef struct Texture Texture;
typedef struct MapConfig MapConfig;
typedef struct EntityDescriptor EntityDescriptor;

enum BlockType {
	BLOCK_TYPE_EMPTY,
	BLOCK_TYPE_ALTAR,
	BLOCK_TYPE_BARS,
	BLOCK_TYPE_BARS_OPEN,
	BLOCK_TYPE_BLOCK,
	BLOCK_TYPE_CHEST,
	BLOCK_TYPE_DOOR,
	BLOCK_TYPE_FINAL_UNLOCK,
	BLOCK_TYPE_ICE,
	BLOCK_TYPE_LADDER,
	BLOCK_TYPE_LADDER_UPPER,
	BLOCK_TYPE_LOCKED_DOOR,
	BLOCK_TYPE_LOOT,
	BLOCK_TYPE_PIT,
	BLOCK_TYPE_PRESSURE_PLATE,
	BLOCK_TYPE_SPAWN,
	BLOCK_TYPE_SPAWN_BAT,
	BLOCK_TYPE_SPAWN_BAT_BOSS,
	BLOCK_TYPE_SPAWN_BOULDER,
	BLOCK_TYPE_SPAWN_EYE,
	BLOCK_TYPE_SPAWN_EYE_BOSS,
	BLOCK_TYPE_SPAWN_GHOST,
	BLOCK_TYPE_SPAWN_GHOST_BOSS,
	BLOCK_TYPE_SPAWN_OGRE,
	BLOCK_TYPE_SPAWN_OGRE_BOSS,
	BLOCK_TYPE_SPIRIT_WALL,
	BLOCK_TYPE_SWITCH,
	BLOCK_TYPE_TORCH,
	BLOCK_TYPE_VANISH,
	BLOCK_TYPE_VOID,
	BLOCK_TYPE_WALL,
	BLOCK_TYPE_WATER,
	BLOCK_TYPE_WIN,
	BLOCK_TYPE_WOODEN_PLANK,
	LAST_BLOCK_TYPE,
};

struct Block {
	int_least8_t type;
	uint_least8_t variant;
	uint_least8_t id;
	uint_least8_t wait;
	uint_least8_t vertical;
	int_least8_t offset[2];
};

typedef Block MapLayout[MAP_WIDTH*MAP_HEIGHT];

struct EntityDescriptor {
	const char *name;
	void (*create)(Entity *);
	void (*update)(Entity *e, float delta);
	void (*use)(Entity *target, Entity *source);
	void (*init)(void);
};

struct Entity {
	int type;
	int active;
	float time;
	float move_time;
	int map_id;
	vec2 position, speed, direction;
	float bounce;
	float yaw;

	int tile_x[2], tile_y[2];
	int tile_rr;

	int health;
	float hurt_time;
};

struct Map {
	vec2 spawn;
	Block blocks[MAP_WIDTH * MAP_HEIGHT];
};

struct Texture {
	int       width;
	int       height;
	const uint32_t *data;
};

struct MapConfig {
	const char *name;
	const char *title;
	MapLayout *layout;
	struct {
		const char *to_map;
		int   id;
	} transports[32];
};

void init_links(void);
void init_maps(void);

void textures_init(void);
void graphics_init(void);
uint32_t sample_texture(Texture *texture, vec2 uv);
uint32_t sample_texture_color(Texture *texture, vec2 uv, uint32_t color);

void decorate_map(Map *);
int  find_ladder(Map *, int id, int *x, int *y);
int  find_map_config(const char *name);

void start_map_init(void);
void dungeon_map_init(void);
void overworld_map_init(void);

Entity *create_entity(int type);
void    remove_entity(Entity *);

int entity_name_to_typeid(const char *name);

void interact(Block *b);
void interact2(Entity *source, int mapid, int map_x, int map_y);

void level_spawn_entity(const char *name, const char *map_name, int x, int y);

extern uint32_t *pixels;
extern float    *z_buffer;
extern int move_forward, move_backward, turn_left, turn_right, move_left, move_right, move_inter;

extern Entity entity_list[2048];
extern Entity *player;

extern MapConfig *map_config_tab[];
extern Map map_tab[];

extern float time;

extern Texture floors_texture;
extern Texture walls_texture;
extern Texture sprites_texture;
extern Texture sky_texture;

extern Map start_map;
extern Map dungeon_map;
extern Map overworld_map;

