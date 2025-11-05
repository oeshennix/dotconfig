.PHONY:build clean

build: main

clean:
	rm main.out

main: main.c freeparser.c
	gcc main.c -o main freeparser.c
