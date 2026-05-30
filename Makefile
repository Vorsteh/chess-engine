CC = clang

CFLAGS = -Wall -Wextra -Iinclude

LIBS = -lraylib

SRC = $(wildcard src/*.c)

OUT = chess-engine

all:
	$(CC) $(CFLAGS) $(SRC) -o $(OUT) $(LIBS)

run: all
	./$(OUT)

clean:
	rm -f $(OUT)

