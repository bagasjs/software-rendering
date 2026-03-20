CC ?= gcc
CFLAGS := -Wall -Wextra
LFLAGS := -lX11 -lXrandr -lm

RELEASE ?= n
ifeq ($(RELEASE),y)
	CFLAGS += -O2 -march=native
endif

build/game.exe: src/platform_rgfw.c src/game.c
	$(CC) $(CFLAGS) -o $@ $^ $(LFLAGS)
