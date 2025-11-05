.PHONY:build clean

build: scripts/memory

clean:
	rm -r scripts

scripts:
	mkdir scripts

scripts/memory: scripts build/memory
	make -C build/memory
	mv build/memory/main scripts/memory
