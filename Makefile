CC = gcc
CFLAGS = -Wall -Wextra -Os `pkg-config --cflags libgpod-1.0 glib-2.0`
LDFLAGS = `pkg-config --libs libgpod-1.0 glib-2.0`

all: spod

spod: main.c
	$(CC) $(CFLAGS) main.c -o spod $(LDFLAGS)

clean:
	rm -f spod
