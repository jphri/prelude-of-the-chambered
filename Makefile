CFLAGS=`pkg-config --cflags sdl3` -Wall -Wextra -Werror -O3 -g
LDFLAGS=`pkg-config --libs sdl3` -O3 -lm

ENTITIES=\
	bat \
	eye \
	ogre \
	ghost \
	boss_bat \
	boss_eye \
	boss_ogre \
	boss_ghost \
	player \
	boulder \

OBJ=main.o\
	game.o\
	texture.o\
	graphics.o\
	textures.o\
	level.o\
	start_level.o\
	dungeon_level.o\
	overworld_level.o\
	ice_level.o\
	crypt_level.o\
	temple_level.o\
	level_layouts.o\
	map_tab.o\
	entity_tab.o\
	entity.o\
	$(addsuffix .o,$(ENTITIES)) 

LAYOUTS=level/crypt.png level/dungeon.png level/ice.png level/overworld.png level/start.png level/temple.png
TEXTURES=textures/floors.png textures/sky.png textures/sprites.png textures/walls.png

all: game

clean:
	rm -f game
	rm -f $(OBJ)
	rm -f level_layouts.c
	rm -f textures.c
	rm -f map_tab.c
	rm -f entity_tab.c

game: $(OBJ)
	$(CC) -o $@ $^ $(LDFLAGS)

%.o: %.c inc.h
	$(CC) -c -o $@ $< $(CFLAGS)

level_layouts.c: mkmaplayout.py $(LAYOUTS)
	echo '#include <stdint.h>' > $@
	echo >> $@
	echo '#include "vecmath.h"' >> $@
	echo '#include "inc.h"' >> $@
	for layout in $(LAYOUTS); do \
		./mkmaplayout.py $$layout $$(echo $$layout | sed -E 's,level/([a-z]+).png,\1,')_level ; \
	done >> $@

textures.c: $(TEXUTRES)
	for texture in $(TEXTURES); do \
		echo 'const unsigned char ' $$(echo $$texture | sed -E 's,textures/([a-z]+).png,\1,')_texture_data '[] = {' ; \
		convert $$texture rgba:- | xxd -i ; \
		echo '};' ; \
	done > $@ 

map_tab.c:
	./mkmaptab start dungeon overworld ice crypt temple > map_tab.c

entity_tab.c:
	./mkenttab $(ENTITIES) > entity_tab.c

start_level_layout.c: level/start.png
	./mkmaplayout.py level/start.png start_level > start_level_layout.c

dungeon_level_layout.c: level/dungeon.png
	./mkmaplayout.py level/dungeon.png dungeon_level > dungeon_level_layout.c

overworld_level_layout.c: level/overworld.png
	./mkmaplayout.py level/overworld.png overworld_level > overworld_level_layout.c

.PHONY: all clean
