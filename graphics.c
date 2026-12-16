#include <stdint.h>

#include "vecmath.h"

#include "inc.h"
#include "pixel_rend.h"

#define INSET 1.0

static void update_world_info(void);

static void ceilcast(void);
static void floorcast(void);
static void draw_sprites(void);
static void draw_walls(void);
static void draw_sky(void);
static void draw_entities(void);

mat4 view;
float camera_yaw;
float camera_height;
mat4 floorcast_view;

static uint32_t floor_color = 0xFFE2CEB3;
static uint32_t ceil_color = 0xFF9BA09C;
static uint32_t wall_color = 0xFF9BA09C;

static int wall_texture  = 0;
static int ceil_texture  = 0;
static int floor_texture = 0;

static int entity_type_bat;
static int entity_type_bat_boss;

static int entity_type_boulder;

static int entity_type_eye;
static int entity_type_eye_boss;

static int entity_type_ogre;
static int entity_type_ogre_boss;

static int entity_type_ghost;
static int entity_type_ghost_boss;

typedef struct BlockInfo BlockInfo;

enum {
	BLOCK_FLOOR  = 1 << 0,
	BLOCK_SPRITE = 1 << 1,
	BLOCK_WALL   = 1 << 2,
	BLOCK_CEIL   = 1 << 3,
	BLOCK_DOOR   = 1 << 4,
};

struct BlockInfo {
	int active;
	struct {
		int n_tiles;
		int *tiles;
		float fps;
		uint32_t color;
	} floor, ceil, wall, sprite, door;
} block_info[LAST_BLOCK_TYPE] = {
	[BLOCK_TYPE_WATER] = {
		.active = BLOCK_FLOOR,
		.floor = {
			.n_tiles = 2,
			.tiles = (int[]){ 9, 10 },
			.fps = 5.0,
			.color = 0xFFFF0000,
		},
	},
	[BLOCK_TYPE_BARS] = {
		.active = BLOCK_SPRITE,
		.sprite = {
			.color = 0xFFDDDDDD,
			.n_tiles = 1, 
			.tiles = (int[]){ 0 },
		}
	},
	[BLOCK_TYPE_BARS_OPEN] = {
		.active = BLOCK_SPRITE,
		.sprite = {
			.color = 0xFFDDDDDD,
			.n_tiles = 1, 
			.tiles = (int[]){ 1 },
		}
	},
	[BLOCK_TYPE_WALL] = {
		.active = BLOCK_WALL,
		.wall = {
			.n_tiles = 1,
			.tiles = (int[]){ 0 },
		}
	},
	[BLOCK_TYPE_LADDER] = {
		.active = BLOCK_FLOOR | BLOCK_SPRITE,
		.floor = {
			.color = 0x00000000,
			.n_tiles = 1,
			.tiles = (int[]){ 1 },
		},
		.sprite = {
			.color = 0xffdddddd,
			.n_tiles = 1,
			.tiles = (int[]){ 11 },
			.fps = 1.0
		}
	},
	[BLOCK_TYPE_LADDER_UPPER] = {
		.active = BLOCK_CEIL | BLOCK_SPRITE,
		.ceil = {
			.color = 0x00000000,
			.n_tiles = 1,
			.tiles = (int[]){ 1 },
		},
		.sprite = {
			.color = 0xffdddddd,
			.n_tiles = 1,
			.tiles = (int[]){ 12 },
			.fps = 1.0
		}
	},
	[BLOCK_TYPE_TORCH] = {
		.active = BLOCK_SPRITE,
		.sprite = {
			.color = 0xff00ffff,
			.n_tiles = 2,
			.tiles = (int[]){ 3, 4 },
			.fps = 10.0
		}
	},
	[BLOCK_TYPE_VANISH] = {
		.active = BLOCK_WALL,
		.wall = {
			.n_tiles = 1,
			.tiles = (int[]){ 1 },
			.fps = 0.0
		}
	},
	[BLOCK_TYPE_PIT] = {
		.active = BLOCK_FLOOR,
		.floor = {
			.n_tiles = 1,
			.tiles = (int[]){ 1 },
		},
	},
	[BLOCK_TYPE_LOOT] = {
		.active = BLOCK_SPRITE,
		.sprite = {
			.n_tiles = 1,
			.tiles = (int[]){ 18 },
			.color = 0xff00ffff,
		},
	},
	[BLOCK_TYPE_WOODEN_PLANK] = {
		.active = BLOCK_FLOOR,
		.floor = {
			.n_tiles = 1,
			.tiles = (int[]){ 25 },
			.color = 0xFF0066B5,
		},
	},
	[BLOCK_TYPE_CHEST] = {
		.active = BLOCK_SPRITE,
		.sprite = {
			.n_tiles = 1,
			.tiles = (int[]){ 16 },
			.color = 0xff00ffff,
		}
	},
	[BLOCK_TYPE_ICE] = {
		.active = BLOCK_FLOOR,
		.floor = {
			.n_tiles = 1,
			.tiles = (int[]){ 16 },
			.color = 0xffff8080
		},
	},
	[BLOCK_TYPE_ALTAR] = {
		.active = BLOCK_SPRITE,
		.sprite = {
			.n_tiles = 1,
			.tiles = (int[]){ 16 + 4 },
			.color = 0xffe4ffe2
		},
	},
	[BLOCK_TYPE_DOOR] = {
		.active = BLOCK_DOOR,
		.door = {
			.n_tiles = 1,
			.tiles = (int[]){ 4 },
		}
	},
	[BLOCK_TYPE_LOCKED_DOOR] = {
		.active = BLOCK_DOOR,
		.door = {
			.n_tiles = 1,
			.tiles = (int[]){ 5 },
		}
	},
	[BLOCK_TYPE_SPIRIT_WALL] = {
		.active = BLOCK_CEIL | BLOCK_FLOOR,
		.ceil = {
			.n_tiles = 1,
			.tiles = (int[]) { 7 },
		},
		.floor = {
			.n_tiles = 1,
			.tiles = (int[]) { 7 },
		},
	},
	[BLOCK_TYPE_VOID] = {
		.active = BLOCK_CEIL | BLOCK_FLOOR,
		.ceil = {
			.n_tiles = 1,
			.tiles = (int[]) { 7 },
		},
		.floor = {
			.n_tiles = 1,
			.tiles = (int[]) { 7 },
		},
	},
	[BLOCK_TYPE_FINAL_UNLOCK] = {
		.active = BLOCK_WALL,
		.wall = {
			.n_tiles = 1,
			.tiles = (int[]) { 11 },
		},
	},
	[BLOCK_TYPE_SWITCH] = {
		.active = BLOCK_WALL,
		.wall = {
			.n_tiles = 1,
			.tiles = (int[]){ 2 },
		},
	},
};

void
graphics_link()
{
	entity_type_bat        = entity_name_to_typeid("bat");
	entity_type_bat_boss   = entity_name_to_typeid("boss_bat");
	entity_type_boulder    = entity_name_to_typeid("boulder");
	entity_type_eye        = entity_name_to_typeid("eye");
	entity_type_eye_boss   = entity_name_to_typeid("boss_eye");
	entity_type_ogre       = entity_name_to_typeid("ogre");
	entity_type_ogre_boss  = entity_name_to_typeid("boss_ogre");
	entity_type_ghost      = entity_name_to_typeid("ghost");
	entity_type_ghost_boss = entity_name_to_typeid("boss_ghost");
}

void
draw_walls()
{
	Map *current_map = map_tab + player->map_id;

	for(int i = 0; i < MAP_WIDTH * MAP_HEIGHT; i++) {
		int x = (i % MAP_WIDTH), y = (i / MAP_WIDTH);
		BlockInfo *info = &block_info[current_map->blocks[i].type];

		if(info->active & BLOCK_WALL) {
			int xx, yy;

			vec2 uv_min, uv_max;
			int t = info->wall.tiles[(uint32_t)(time * info->wall.fps) % info->wall.n_tiles];
			if(t == -1) 
				t = wall_texture;
			vec2 tile = {
				(int)(t % 8) * 16.0 / 128.0 + 8.0 / 128.0,
				(int)(t / 8) * 16.0 / 128.0 + 8.0 / 128.0,
			};
			vec2_sub(uv_min, tile, (vec2){ (8.0 - INSET) / 128.0, (8.0 - INSET) / 128.0 });
			vec2_add(uv_max, tile, (vec2){ (8.0 - INSET) / 128.0, (8.0 - INSET) / 128.0 });
			uint32_t color;
			
			if(info->wall.color)
				color = info->wall.color;
			else
				color = wall_color;

			#define TEST(DIR_X, DIR_Y) \
				(xx = x + DIR_X, yy = y + DIR_Y, \
				 xx >= 0 && yy < MAP_WIDTH && yy >= 0 && yy <= MAP_HEIGHT && \
				 !(block_info[current_map->blocks[xx + yy * MAP_WIDTH].type].active & BLOCK_WALL))

			if(TEST(-1, 0))
				draw_wall(
						(vec2){ x, y + 0 }, 
						(vec2){ x, y + 1 }, 
						uv_min, uv_max, color
				);

			if(TEST( 1, 0))
				draw_wall(
						(vec2){ x + 1, y + 0 }, 
						(vec2){ x + 1, y + 1 }, 
						uv_min, uv_max, color
				);

			if(TEST(0,-1))
				draw_wall(
						(vec2){ x + 0, y }, 
						(vec2){ x + 1, y }, 
						uv_min, uv_max, color
				);

			if(TEST(0, 1))
				draw_wall(
						(vec2){ x + 0, y + 1 }, 
						(vec2){ x + 1, y + 1 }, 
						uv_min, uv_max, color
				);

			#undef TEST
		}
	}
}

void
draw_doors()
{
	Map *current_map = map_tab + player->map_id;

	for(int i = 0; i < MAP_WIDTH * MAP_HEIGHT; i++) {
		int x = (i % MAP_WIDTH), y = (i / MAP_WIDTH);
		BlockInfo *info = &block_info[current_map->blocks[i].type];
		if(info->active & BLOCK_DOOR) {
			vec2 uv_min, uv_max;
			vec2 p1, p2;
			uint32_t color;

			if(info->door.color)
				color = info->door.color;
			else
				color = wall_color;

			int t = info->door.tiles[(uint32_t)(time * info->door.fps) % info->door.n_tiles];

			vec2 tile = {
				(int)(t % 8) * 16.0 / 128.0 + 8.0 / 128.0,
				(int)(t / 8) * 16.0 / 128.0 + 8.0 / 128.0,
			};

			vec2_sub(uv_min, tile, (vec2){ (8.0 - INSET) / 128.0, (8.0 - INSET) / 128.0 });
			vec2_add(uv_max, tile, (vec2){ (8.0 - INSET) / 128.0, (8.0 - INSET) / 128.0 });

			if(current_map->blocks[i].vertical) {
				p1[0] = x + 0.5;
				p1[1] = y + 0.0;

				p2[0] = x + 0.5;
				p2[1] = y + 1.0;
			} else {
				p1[1] = y + 0.5;
				p1[0] = x + 0.0;

				p2[1] = y + 0.5;
				p2[0] = x + 1.0;
			}

			draw_wall(p1, p2, uv_min, uv_max, color);
		}	
	}
}

void
draw_sprites()
{
	Map *current_map = map_tab + player->map_id;

	for(int i = 0; i < MAP_WIDTH * MAP_HEIGHT; i++) {
		int x = (i % MAP_WIDTH), y = (i / MAP_WIDTH);
		BlockInfo *info = &block_info[current_map->blocks[i].type];
		if(info->active & BLOCK_SPRITE) {
			vec2 uv_min, uv_max;
			vec2 p;
			int t = info->sprite.tiles[(uint32_t)(time * info->sprite.fps) % info->sprite.n_tiles];
			vec2 tile = {
				(int)(t % 8) * 16.0 / 128.0 + 8.0 / 128.0,
				(int)(t / 8) * 16.0 / 128.0 + 8.0 / 128.0,
			};
			vec2_sub(uv_min, tile, (vec2){ (8.0 - INSET) / 128.0, (8.0 - INSET) / 128.0 });
			vec2_add(uv_max, tile, (vec2){ (8.0 - INSET) / 128.0, (8.0 - INSET) / 128.0 });

			p[0] = x + 0.5;
			p[1] = y + 0.5;
			vec2 offset;
			offset[0] = current_map->blocks[i].offset[0] * (float)(1.0 / 127);
			offset[1] = current_map->blocks[i].offset[1] * (float)(1.0 / 127);

			vec2_add(p, p, offset);
			draw_sprite(p, uv_min, uv_max, info->sprite.color);
		} else if(current_map->blocks[i].type == BLOCK_TYPE_SPIRIT_WALL) {
			uint32_t hash = ((uint32_t)x * 0x1f1f1f1f) ^ (uint32_t)y;

			#define NEXT() \
				hash *= 0x7AAADEAD; hash ^= (hash >> 16) | (hash << 16)

			for(int i = 0; i < 6; i++) {
				vec2 uv_min, uv_max;
				vec2 p;
				p[0] = (float)hash / UINT32_MAX + x; NEXT();
				p[1] = (float)hash / UINT32_MAX + y; NEXT();

				int t = 4 * 8 + 6;
				vec2 tile = {
					(int)(t % 8) * 16.0 / 128.0 + 8.0 / 128.0,
					(int)(t / 8) * 16.0 / 128.0 + 8.0 / 128.0,
				};
				vec2_sub(uv_min, tile, (vec2){ (8.0 - INSET) / 128.0, (8.0 - INSET) / 128.0 });
				vec2_add(uv_max, tile, (vec2){ (8.0 - INSET) / 128.0, (8.0 - INSET) / 128.0 });
				vec2 offset;
				offset[0] = current_map->blocks[i].offset[0] * (float)(1.0 / 127);
				offset[1] = current_map->blocks[i].offset[1] * (float)(1.0 / 127);

				vec2_add(p, p, offset);
				draw_sprite(p, uv_min, uv_max, 0x202020);
			}
		}
	}
}

void
draw_sky()
{
	float v_delta = 1.0 / HEIGHT;
	float u_delta = 0.25 / WIDTH;

	float v = 0.05 + -camera_height / 16.0;
	for(int y = 0; y < HEIGHT / 2; y++) {
		float u = (-camera_yaw / (M_PI * 2.0));
		for(int x = 0; x < WIDTH; x++) {
			if(z_buffer[x + y * WIDTH] == 0.0)
				pixels[x + y * WIDTH] = sample_texture_color(&sky_texture, (vec2){ u, v }, 0xFFFFFFFF);
			u += u_delta;
		}
		v += v_delta;
	}
}

void
ceilcast()
{
	Map *current_map = map_tab + player->map_id;

	for(int y = 0; y < HEIGHT / 2; y++) {
		float yy = 2.0f * ((1 - y / (float)HEIGHT) - 0.5);
		float zz = ((-camera_height + 0.5) / yy);

		if(zz < 0)
			zz *= -1.0;

		if(zz > MAX_VIEW_Z)
			continue;

		vec4 p1 = { -zz, yy, zz, 1.0 };
		vec4 p2 = {  zz, yy, zz, 1.0 };

		mat4_mul_vec4(p1, floorcast_view, p1);
		mat4_mul_vec4(p2, floorcast_view, p2);

		float x_delta = (p2[0] - p1[0]) / WIDTH;
		float z_delta = (p2[2] - p1[2]) / WIDTH;

		float wx = p1[0];
		float wz = p1[2];

		for(int x = 0; x < WIDTH; x++) {
			vec2 tile_coord = { wx / 1.0, wz / 1.0 };
			vec2 tile_index = { floorf(tile_coord[0]), floorf(tile_coord[1]) };

			vec2 uv = { 
				tile_coord[0] - tile_index[0],
				tile_coord[1] - tile_index[1]
			};

			int map_x = tile_index[0];
			int map_y = tile_index[1];
			int t = ceil_texture;
			uint32_t color = ceil_color;

			if(map_x >= 0 && map_x < MAP_WIDTH && map_y >= 0 && map_y < MAP_HEIGHT) {
				BlockInfo *info = &block_info[current_map->blocks[map_x + map_y * MAP_WIDTH].type];
				if(info->active & BLOCK_CEIL) {
					t = info->ceil.tiles[(uint32_t)(time * info->ceil.fps) % info->ceil.n_tiles];
					if(t == -1)
						t = ceil_texture;
					if(info->floor.color)
						color = info->floor.color;
				}
			}

			if(t == -1)
				continue;

			float tile_x = (int)(t % 8) * 16.0 / 128;
			float tile_y = (int)(t / 8) * 16.0 / 128;
			vec2_mul(uv, uv, (vec2){ 16.0 / 128.0, 16.0 / 128.0 });
			vec2_add(uv, uv, (vec2){ tile_x, tile_y });

			pixels[x + y * WIDTH] = 0xFF000000 | sample_texture_color(&floors_texture, uv, color);
			z_buffer[x + y * WIDTH] = 1.0 / zz;

			wx += x_delta;
			wz += z_delta;
		}
	}
}

void
floorcast()
{
	Map *current_map = map_tab + player->map_id;

	for(int y = HEIGHT / 2; y < HEIGHT; y++) {
		float yy = 2.0f * ((1 - y / (float)HEIGHT) - 0.5);
		float zz = -((camera_height + 0.5) / yy);

		if(zz < 0)
			zz *= -1.0;

		if(zz > MAX_VIEW_Z)
			continue;

		vec4 p1 = { -zz, yy, zz, 1.0 };
		vec4 p2 = {  zz, yy, zz, 1.0 };

		mat4_mul_vec4(p1, floorcast_view, p1);
		mat4_mul_vec4(p2, floorcast_view, p2);

		float x_delta = (p2[0] - p1[0]) / WIDTH;
		float z_delta = (p2[2] - p1[2]) / WIDTH;

		float wx = p1[0];
		float wz = p1[2];

		for(int x = 0; x < WIDTH; x++) {
			vec2 tile_coord = { wx / 1.0, wz / 1.0 };
			vec2 tile_index = { floorf(tile_coord[0]), floorf(tile_coord[1]) };

			vec2 uv = { 
				tile_coord[0] - tile_index[0],
				tile_coord[1] - tile_index[1]
			};

			int map_x = tile_index[0];
			int map_y = tile_index[1];
			int t = floor_texture;
			uint32_t color = floor_color;

			if(map_x >= 0 && map_x < MAP_WIDTH && map_y >= 0 && map_y < MAP_HEIGHT) {
				BlockInfo *info = &block_info[current_map->blocks[map_x + map_y * MAP_WIDTH].type];
				if(info->active & BLOCK_FLOOR) {
					t = info->floor.tiles[(uint32_t)(time * info->floor.fps) % info->floor.n_tiles];
					if(t == -1)
						t = floor_texture;
					if(info->floor.color)
						color = info->floor.color;
				}
			}

			if(t == -1)
				continue;

			float tile_x = (int)(t % 8) * 16.0 / 128;
			float tile_y = (int)(t / 8) * 16.0 / 128;
			vec2_mul(uv, uv, (vec2){ 16.0 / 128.0, 16.0 / 128.0 });
			vec2_add(uv, uv, (vec2){ tile_x, tile_y });

			pixels[x + y * WIDTH] = 0xFF000000 | sample_texture_color(&floors_texture, uv, color);
			z_buffer[x + y * WIDTH] = 1.0 / zz;

			wx += x_delta;
			wz += z_delta;
		}
	}
}

void
update_view(void)
{
	vec3 actual_camera;

	mat4_ident(view);
	mat4_ident(floorcast_view);

	vec3 left = { -player->direction[1], 0.0, player->direction[0] };
	actual_camera[0] = player->position[0];
	actual_camera[1] = 0.0;
	actual_camera[2] = player->position[1];
	actual_camera[0] += (sinf(player->move_time * 1.5f * 2 * M_PI) * 0.025f) * left[0];
	actual_camera[1]  = fabsf(cosf(player->move_time * 1.5f * 2 * M_PI) * 0.05f);
	actual_camera[2] += (sinf(player->move_time * 1.5f * 2 * M_PI) * 0.025f) * left[2];

	camera_yaw = player->yaw;
	camera_height = actual_camera[1];

	const float view_sinv = sinf(-player->yaw);
	const float view_cosv = cosf(-player->yaw);
	const float floorcast_sinv = -view_sinv;
	const float floorcast_cosv =  view_cosv;

	mat4_mul(view, view, (mat4) {
		{ view_cosv, 0.0, -view_sinv, 0.0 },
		{ 0.0, 1.0, 0.0, 0.0 },
		{ view_sinv, 0.0, view_cosv, 0.0 },
		{ 0.0, 0.0, 0.0, 1.0 }
	});

	mat4_mul(view, view, (mat4) {
		{ 1.0, 0.0, 0.0, -actual_camera[0], },
		{ 0.0, 1.0, 0.0,  actual_camera[1], },
		{ 0.0, 0.0, 1.0, -actual_camera[2], },
		{ 0.0, 0.0, 0.0, 1.0, },
	});

	mat4_mul(floorcast_view, floorcast_view, (mat4) {
		{ 1.0, 0.0, 0.0, actual_camera[0], },
		{ 0.0, 1.0, 0.0, actual_camera[1], },
		{ 0.0, 0.0, 1.0, actual_camera[2], },
		{ 0.0, 0.0, 0.0, 1.0, },
	});

	mat4_mul(floorcast_view, floorcast_view, (mat4) {
		{ floorcast_cosv, 0.0, -floorcast_sinv, 0.0 },
		{ 0.0, 1.0, 0.0, 0.0 },
		{ floorcast_sinv, 0.0, floorcast_cosv, 0.0 },
		{ 0.0, 0.0, 0.0, 1.0 }
	});
}

void
draw_entities(void)
{
	int id;
	vec2 uv1, uv2;

	for(int i = 0; i < 2048; i++) {
		Entity *e = entity_list + i;
		if(!e->active || e->map_id != player->map_id)
			continue;

		#define MAKE_UV(ID) \
			uv1[0] = (ID % 8) * 16.0 / 128.0; \
			uv1[1] = (ID / 8) * 16.0 / 128.0; \
			uv2[0] = uv1[0] + 16.0 / 128.0; \
			uv2[1] = uv1[1] + 16.0 / 128.0; \
			uv1[0] += 0.002; \
			uv1[1] += 0.002; \
			uv2[0] -= 0.002; \
			uv2[1] -= 0.002; \

		if(e->type == entity_type_bat || e->type == entity_type_bat_boss) {
			id = 32 + (int)(e->time * 10.0) % 2;
			MAKE_UV(id);
			draw_sprite(e->position, uv1, uv2, e->hurt_time <= 0 ? (e->type == entity_type_bat ? 0xff003d75 : 0xff00ffff) : 0xff0000ff);
		} else if(e->type == entity_type_boulder) {
			id = 8 + (int)(e->time * 10.0) % 2;
			MAKE_UV(id);
			draw_sprite(e->position, uv1, uv2, 0xff93A2AF);
		} else if(e->type == entity_type_eye || e->type == entity_type_eye_boss) {
			id = 36 + (int)(e->time * 10.0) % 2;
			MAKE_UV(id);
			draw_sprite(e->position, uv1, uv2, e->hurt_time <= 0 ? (e->type == entity_type_eye ? 0xffffec84 : 0xff00ffff) : 0xff0000ff);
		} else if(e->type == entity_type_ogre || e->type == entity_type_ogre_boss) {
			id = 34 + (int)(e->time * 10.0) % 2;
			MAKE_UV(id);
			draw_sprite(e->position, uv1, uv2, e->hurt_time <= 0 ? (e->type == entity_type_ogre ? 0xff21A882 : 0xff00ffff) : 0xff0000ff);
		} else if(e->type == entity_type_ghost || e->type == entity_type_ghost_boss) {
			id = 38 + (int)(e->time * 10.0) % 2;
			MAKE_UV(id);
			draw_sprite(e->position, uv1, uv2, e->hurt_time <= 0 ? (e->type == entity_type_ghost ? 0xffffffff : 0xff00ffff) : 0xff0000ff);
		}
	}
}

void
post_process()
{
	static const uint32_t kernel[4][4] = {
		{ 0,  8,  2, 10},
		{12,  4, 14,  6},
		{ 3, 11,  1,  9},
		{15,  7, 13,  5}
	};

	const float slope = (1.0) / (MIN_VIEW_Z - MAX_VIEW_Z);

	for(int y = 0; y < HEIGHT; y++)
		for(int x = 0; x < WIDTH; x++) {
			uint32_t pixel = pixels[x + y * WIDTH];
			int32_t r = (pixel >> 16) & 0xFF;
			int32_t g = (pixel >>  8) & 0xFF;
			int32_t b = (pixel >>  0) & 0xFF;

			float z = 1.0 / z_buffer[x + y * WIDTH];
			float sl = slope * (z - MAX_VIEW_Z);

			int32_t br = (sl) * 0xFF;
			if(br > 0xFF) 
				br = 0xFF;

			r = (int32_t)(r * br) >> 8;
			g = (int32_t)(g * br) >> 8;
			b = (int32_t)(b * br) >> 8;

			(void)kernel;

			int32_t threshold = kernel[y % 4][x % 4];
			r = r + (threshold - 8) * 1;
			g = g + (threshold - 8) * 1;
			b = b + (threshold - 8) * 1;
			
			if(r < 0) r = 0;
			if(g < 0) g = 0;
			if(b < 0) b = 0;

			if(r > 0xFF) r = 0xFF;
			if(g > 0xFF) g = 0xFF;
			if(b > 0xFF) b = 0xFF;

			r &= 0xF0;
			g &= 0xF0;
			b &= 0xF0;

			pixels[x + y * WIDTH] =
				0xFF000000
				| r << 16
				| g <<  8
				| b <<  0;
		}
}

void
update_world_info(void)
{
	static MapConfig *old_map_config;

	MapConfig *current_map_config = map_config_tab[player->map_id];

	if(old_map_config != current_map_config) {
		old_map_config = current_map_config;

		if(strcmp(current_map_config->name, "dungeon") == 0) {
			floor_color = 0xFF514A8E;
			ceil_color = 0xFF514A8E;
			wall_color = 0xFF5449C6;
		} else if(strcmp(current_map_config->name, "overworld") == 0) {
			floor_color = 0xFF00FF00;
			ceil_color = 0x00000000;
			wall_color = 0xFFA0A0A0;

			ceil_texture  = -1;
			floor_texture = 8 * 3;
		} else {
			wall_texture  = 0;
			ceil_texture  = 0;
			floor_texture = 0;

			floor_color = 0xFFE2CEB3;
			ceil_color = 0xFF9BA09C;
			wall_color = 0xFF9BA09C;
		}
	}
}

void
game_render()
{
	update_world_info();
	update_view();

	ceilcast();
	floorcast();
	draw_walls();
	draw_doors();
	draw_sprites();
	draw_entities();

	post_process();
	draw_sky();
}
