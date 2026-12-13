.PHONY: all clean



build/controller.o: src/controller.c
	mkdir -p build
	gcc -g -O0 -Wall -Wextra -c -o build/controller.o src/controller.c

controller: build/controller.o
	mkdir -p target
	gcc -g -o target/controller build/controller.o

build/globals.o: src/globals.c
	mkdir -p build
	gcc -g -O0 -Wall -Wextra -c -o build/globals.o src/globals.c

build/hello.o: src/hello.c
	mkdir -p build
	gcc -g -O0 -Wall -Wextra -c -o build/hello.o src/hello.c

build/node.o: src/node.c
	mkdir -p build
	gcc -g -O0 -Wall -Wextra -c -o build/node.o src/node.c

node: build/node.o build/hello.o build/globals.o
	mkdir -p target
	gcc -g -o target/node build/node.o build/hello.o build/globals.o

all: controller node

clean:
	rm -f build/*
	rm -f target/*