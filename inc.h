#define WIDTH 200
#define HEIGHT 150
#define SCALE 4

void textures_init(void);

void update_view(vec3 position, float yaw);

void floorcast(void);
void draw_wall(vec2 p1, vec2 p2);

extern uint32_t pixels[WIDTH * HEIGHT];
extern float    z_buffer[WIDTH * HEIGHT];
extern int move_forward, move_backward, turn_left, turn_right, move_left, move_right;

extern uint32_t *floors_texture;
extern uint32_t *walls_texture;

