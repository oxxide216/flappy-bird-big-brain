exec = test.out
source = $(wildcard src/*.c)
ldflags = -I./src/include -L./lib -lraylib -lGL -lm -lpthread -ldl -lrt -lX11


cflags = -g3 -Wall -Wextra
cc = gcc

make:
	$(cc) $(cflags) $(source) $(ldflags) -o $(exec)

clean:
	rm *.out
