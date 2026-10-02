CFLAGS=`pkg-config --cflags sdl3` -Wall -Wextra -Werror -O3 -g
LDFLAGS=`pkg-config --libs sdl3` -lm

OBJ=main.o\
	game.o\
	texture.o\
	graphics.o\
	start_level.o

all: game

clean:
	rm -f game
	rm -f $(OBJ)

game: $(OBJ)
	$(CC) -o $@ $^ $(LDFLAGS)

%.o: %.c
	$(CC) -c -o $@ $< $(CFLAGS)

.PHONY: all clean
