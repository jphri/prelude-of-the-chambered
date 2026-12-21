void enemy_use(Entity *self, Entity *target);
void enemy_update(Entity *self, float delta); 
void enemy_update_speed(Entity *self, float delta, float speed);

void enemy_draw(Entity *self, float fps, int id, uint32_t color);
