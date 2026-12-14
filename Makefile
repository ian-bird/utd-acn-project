.PHONY: all clean

build/dvector.o: src/dvector.c
	mkdir -p build
	gcc -g -O0 -Wall -Wextra -c -o build/dvector.o src/dvector.c

build/controller.o: src/controller.c
	mkdir -p build
	gcc -g -O0 -Wall -Wextra -c -o build/controller.o src/controller.c

controller: build/controller.o
	gcc -g -o controller build/controller.o

build/globals.o: src/globals.c
	mkdir -p build
	gcc -g -O0 -Wall -Wextra -c -o build/globals.o src/globals.c

build/hello.o: src/hello.c
	mkdir -p build
	gcc -g -O0 -Wall -Wextra -c -o build/hello.o src/hello.c

build/node.o: src/node.c
	mkdir -p build
	gcc -g -O0 -Wall -Wextra -c -o build/node.o src/node.c

node: build/node.o build/hello.o build/globals.o build/dvector.o
	gcc -g -o node build/node.o build/hello.o build/globals.o build/dvector.o

all: controller node

clean:
	rm -f build/*
	rm controller
	rm node