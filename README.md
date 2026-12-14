Ian Bird
irb170030

build the project with:
```
make clean
make all
```
The make file should work without any issues.

you can then run the code as specified from the project root.

NOTE: it is VERY IMPORTANT that the topology file has EXACTLY 1 trailing newline.
If the file doesn't end with a newline, the topology will not be loaded properly.
If there are 2, it will not either.

this is valid:
`0 1\n1 2\n2 3\n`

this is not:
`0 1\n1 2\n2 3`

source files:
* controller.c
* dvector.c
* dvector.h
* globals.c
* globals.h
* hello.c
* hello.h
* multi.c
* multi.h
* node.c