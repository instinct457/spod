CC = gcc
CFLAGS = -Wall -Wextra -Os `pkg-config --cflags libgpod-1.0 glib-2.0`
LDFLAGS = `pkg-config --libs libgpod-1.0 glib-2.0` -lncurses

all: spod

spod: spod.c spod.h
	$(CC) $(CFLAGS) spod.c -o spod $(LDFLAGS)

clean:
	rm -f spod
