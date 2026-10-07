CFLAGS=`pkg-config --cflags sdl3` -Wall -Wextra -Werror -O3 -g
LDFLAGS=`pkg-config --libs sdl3` -lm

OBJ=main.o\
	game.o\
	texture.o\
	graphics.o\
	level.o\
	start_level.o\
	dungeon_level.o\
	overworld_level.o\
	start_level_layout.o\
	dungeon_level_layout.o\
	overworld_level_layout.o\

all: game

clean:
	rm -f game
	rm -f $(OBJ)
	rm -f start_level_layout.c dungeon_level_layout.c overworld_level_layout.c

game: $(OBJ)
	$(CC) -o $@ $^ $(LDFLAGS)

%.o: %.c
	$(CC) -c -o $@ $< $(CFLAGS)

start_level_layout.c: level/start.png
	./mkmaplayout.py level/start.png start_level > start_level_layout.c

dungeon_level_layout.c: level/dungeon.png
	./mkmaplayout.py level/dungeon.png dungeon_level > dungeon_level_layout.c

overworld_level_layout.c: level/overworld.png
	./mkmaplayout.py level/overworld.png overworld_level > overworld_level_layout.c

.PHONY: all clean
