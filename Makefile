all:
	gcc src/main.c src/game_loop.c -o main -lraylib -lm -lpthread -ldl -lrt -lX11
	./main

