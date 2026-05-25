CC = gcc
CFLAGS = -Wall -Wextra -std=c11
LIBS = -lpthread

all: http_server

http_server: http_server.c
	$(CC) $(CFLAGS) -o http_server http_server.c $(LIBS)

clean:
	rm -f http_server