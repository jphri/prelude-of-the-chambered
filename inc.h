#define WIDTH 200
#define HEIGHT 150
#define SCALE 4

#define MAP_WIDTH 64
#define MAP_HEIGHT 64

typedef struct Map Map;
typedef struct Block Block;
typedef struct Entity Entity;
typedef struct Level Level;
typedef struct Texture Texture;
typedef struct MapConfig MapConfig;
typedef enum EntityType EntityType;
typedef struct EntityDescriptor EntityDescriptor;

struct Block {
	enum {
		BLOCK_TYPE_EMPTY,
		BLOCK_TYPE_WALL,
		BLOCK_TYPE_PIT,
		BLOCK_TYPE_VANISH,
		BLOCK_TYPE_CHEST,
		BLOCK_TYPE_WATER,
		BLOCK_TYPE_TORCH,
		BLOCK_TYPE_BARS,
		BLOCK_TYPE_BARS_OPEN,
		BLOCK_TYPE_LADDER,
		BLOCK_TYPE_LADDER_UPPER,
		BLOCK_TYPE_LOOT,
		BLOCK_TYPE_DOOR,
		BLOCK_TYPE_SWITCH,
		BLOCK_TYPE_PRESSURE_PLATE,
		BLOCK_TYPE_ICE,
		BLOCK_TYPE_LOCKED_DOOR,
		BLOCK_TYPE_ALTAR,
		BLOCK_TYPE_SPIRIT_WALL,
		BLOCK_TYPE_BLOCK,
		BLOCK_TYPE_FINAL_UNLOCK,
		BLOCK_TYPE_WIN,
		BLOCK_TYPE_WOODEN_PLANK,
		BLOCK_TYPE_SPAWN,
		BLOCK_TYPE_SPAWN_BOULDER,
		BLOCK_TYPE_SPAWN_BAT,
		BLOCK_TYPE_SPAWN_BAT_BOSS,
		BLOCK_TYPE_SPAWN_OGRE,
		BLOCK_TYPE_SPAWN_OGRE_BOSS,
		BLOCK_TYPE_SPAWN_EYE,
		BLOCK_TYPE_SPAWN_EYE_BOSS,
		BLOCK_TYPE_SPAWN_GHOST,
		BLOCK_TYPE_SPAWN_GHOST_BOSS,
		BLOCK_TYPE_VOID,
		LAST_BLOCK_TYPE,
	} type;
	vec2 offset;
	int  id;
	int  wait;
	int  vertical;
};

typedef Block MapLayout[MAP_WIDTH*MAP_HEIGHT];

enum EntityType {
	ENTITY_BAT,
	ENTITY_PLAYER,
	ENTITY_BOULDER,
	ENTITY_EYE,
	ENTITY_OGRE,
	ENTITY_GHOST,
	ENTITY_BAT_BOSS,
	ENTITY_OGRE_BOSS,
	ENTITY_EYE_BOSS,
	ENTITY_GHOST_BOSS,
};

struct EntityDescriptor {
	int type;
	const char *name;
	void (*update)(Entity *e, float delta);
};

struct Entity {
	int type;

	int active;
	float time;
	float move_time;
	vec2 position, speed, direction;
	float yaw;

	int tile_x[2], tile_y[2];
	int tile_rr;
};

struct Map {
	vec2 spawn;

	Entity entities[2048];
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

void textures_init(void);
void graphics_init(void);
uint32_t sample_texture(Texture *texture, vec2 uv);
uint32_t sample_texture_color(Texture *texture, vec2 uv, uint32_t color);

void decorate_map(Map *);
int  find_ladder(Map *, int id, int *x, int *y);

void start_map_init(void);
void dungeon_map_init(void);
void overworld_map_init(void);

Entity *create_entity(Map *, int type);
void    remove_entity(Map *, Entity *e);

int entity_name_to_typeid(const char *name);

void interact(Block *b);

extern uint32_t *pixels;
extern float    *z_buffer;
extern int move_forward, move_backward, turn_left, turn_right, move_left, move_right, move_inter;

extern Entity player;
extern Map *current_map;

extern MapConfig *current_map_config;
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

