.PHONY:build clean

ifndef CC
	CC=gcc
	export CC
endif

build: scripts/memory
clean:
	rm -r scripts

scripts:
	mkdir scripts

scripts/memory: scripts build/memory
	$(CC) 'build/memory.c' -o 'scripts/memory'
