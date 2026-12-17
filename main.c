#include <SDL3/SDL_render.h>
#include <stdint.h>
#include <stdio.h>
#include <stdbool.h>
#include <SDL3/SDL.h>

#include <stdlib.h>

#include "vecmath.h"

#include "inc.h"
#include "pixel_rend.h"

void game_init(void);
void game_render(void);
void game_update(float delta);

void pxfb_init(void);
void pxfb_flush(void);

static void process_events();

SDL_Window *window;
static bool running;
static Uint64 old_ticks, new_ticks;
static float fps_time;
static int fps;

int
main()
{
	if(!SDL_Init(SDL_INIT_VIDEO)) {
		fprintf(stderr, "SDL_Init(): %s\n", SDL_GetError());
		return 1;
	}

	if(!(window = SDL_CreateWindow("window", WIDTH * SCALE, HEIGHT * SCALE, SDL_WINDOW_OPENGL))) {
		fprintf(stderr, "SDL_CreateWindowAndRenderer: %s\n", SDL_GetError());
		return -1;
	}

	game_init();
	init_links();
	pxfb_init();

	running = true;
	old_ticks = SDL_GetTicksNS();
	while(running) {
		double delta;
		process_events();

		new_ticks = SDL_GetTicksNS();
	    delta = (new_ticks - old_ticks) / 1000000000.0;
		old_ticks = new_ticks;

		game_update(delta);
		game_render();
		pxfb_flush();

		fps_time += delta;
		fps++;

		if(fps_time > 1.0) {
			extern int __debug_entity_count;
			printf("FPS: %d | entity count: %d\n", fps, __debug_entity_count);
			fps_time = 0;
			fps = 0;
		}
	}
	
	SDL_DestroyWindow(window);
	SDL_Quit();
	return 0;
}

void
process_events()
{
	SDL_Event event;

	while(SDL_PollEvent(&event)) {
		switch(event.type) {
			case SDL_EVENT_QUIT:
				running = false;
				break;

			case SDL_EVENT_KEY_DOWN:
			case SDL_EVENT_KEY_UP:
				if(event.key.scancode == SDL_SCANCODE_W) move_forward  = event.type == SDL_EVENT_KEY_DOWN;
				if(event.key.scancode == SDL_SCANCODE_S) move_backward = event.type == SDL_EVENT_KEY_DOWN;
				if(event.key.scancode == SDL_SCANCODE_A) turn_left     = event.type == SDL_EVENT_KEY_DOWN;
				if(event.key.scancode == SDL_SCANCODE_D) turn_right    = event.type == SDL_EVENT_KEY_DOWN;
				if(event.key.scancode == SDL_SCANCODE_Q) move_left     = event.type == SDL_EVENT_KEY_DOWN;
				if(event.key.scancode == SDL_SCANCODE_E) move_right    = event.type == SDL_EVENT_KEY_DOWN;
				if(event.key.scancode == SDL_SCANCODE_I) move_inter    = event.type == SDL_EVENT_KEY_DOWN;
				break;
				
		}
	}
}


