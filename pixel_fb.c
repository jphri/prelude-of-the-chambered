#include <stdint.h>

#include <stdio.h>
#include <stdlib.h>
#include <SDL3/SDL.h>

#include "vecmath.h"
#include "inc.h"
#include "pixel_rend.h"

static void lock_texture(void);
static void unlock_texture(void);

extern SDL_Window *window;

static SDL_Renderer *renderer;
static SDL_Texture *texture;

uint32_t *pixels;
float    *z_buffer;
int       pitch;

void
pxfb_init()
{
	renderer = SDL_CreateRenderer(window, NULL);
	texture = SDL_CreateTexture(renderer, SDL_PIXELFORMAT_ABGR8888, SDL_TEXTUREACCESS_STREAMING, WIDTH, HEIGHT);
	SDL_SetTextureScaleMode(texture, SDL_SCALEMODE_NEAREST);
	lock_texture();
}

void
pxfb_flush()
{
	unlock_texture();
	SDL_SetRenderDrawColor(renderer, 0x00, 0x00, 0x00, 0x00);
	SDL_RenderClear(renderer);
	SDL_RenderTexture(renderer, texture, &(SDL_FRect) {
			.x = 0, 
			.y = 0,
			.w = WIDTH,
			.h = HEIGHT
			}, &(SDL_FRect) {
			.x = 0,
			.y = 0,
			.w = WIDTH * SCALE,
			.h = HEIGHT * SCALE
			});
	SDL_RenderPresent(renderer);
	lock_texture();

	memset(z_buffer, 0, sizeof(z_buffer[0]) * WIDTH * HEIGHT);
	memset(pixels, 0,   HEIGHT * pitch);
}

void
lock_texture()
{
	SDL_LockTexture(texture, NULL, (void**)&pixels, &pitch);
	if(!z_buffer) {
		z_buffer = malloc(WIDTH * HEIGHT * sizeof(z_buffer[0]));
		if(!z_buffer) {
			perror("malloc()");
			exit(EXIT_FAILURE);
		}
	}
}

void
unlock_texture()
{
	SDL_UnlockTexture(texture);
}
