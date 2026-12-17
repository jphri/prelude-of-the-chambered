CFLAGS=`pkg-config --cflags sdl3` -Wall -Wextra -Werror -O3 -g
LDFLAGS=`pkg-config --libs sdl3` -O3 -lm

OBJ=main.o\
	game.o\
	pixel_fb.o\
	pixel_bck.o\
	texture.o\
	graphics.o\
	textures.o\
	level.o\
	entity.o\
	config.o\
	$(shell ./mkobj < config)

TEXTURES=textures/floors.png textures/sky.png textures/sprites.png textures/walls.png

all: game

clean:
	rm -f game
	rm -f $(OBJ)
	rm -f textures.c
	rm -f config.c

game: $(OBJ)
	$(CC) -o $@ $^ $(LDFLAGS)

config.o: config.c inc.h
	$(CC) -c -o $@ $< $(CFLAGS)

config.c: config mkconfigc
	./mkconfigc < config > config.c

%.o: %.c inc.h
	$(CC) -c -o $@ $< $(CFLAGS)

%.o: entity/%.c inc.h
	$(CC) -c -o $@ $< $(CFLAGS)

%.o: level/%.c inc.h
	$(CC) -c -o $@ $< $(CFLAGS)

%_layout.c: level/%.png mkmaplayout
	echo '#include <stdint.h>' > $@
	echo >> $@
	echo '#include "vecmath.h"' >> $@
	echo '#include "inc.h"' >> $@
	convert $< txt:- | ./mkmaplayout $* >> $@

pixel_bck.o pixel_fb.o texture.o textures.o graphics.o: pixel_rend.h inc.h vecmath.h

textures.c: $(TEXTURES)
	for texture in $(TEXTURES); do \
		echo 'const unsigned char ' $$(echo $$texture | sed -E 's,textures/([a-z]+).png,\1,')_texture_data '[] = {' ; \
		convert $$texture rgba:- | xxd -i ; \
		echo '};' ; \
	done > $@ 

.PHONY: all clean
.SUFFIXES:
