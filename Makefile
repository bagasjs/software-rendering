CC ?= gcc
CFLAGS := -Wall -Wextra
LFLAGS := -lX11 -lXrandr -lm

build/game.exe: src/platform_rgfw.c src/game.c
	$(CC) $(CFLAGS) -o $@ $^ $(LFLAGS)
