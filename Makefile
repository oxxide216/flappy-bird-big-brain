exec = flappy
source = $(wildcard src/*.c)
ldflags = -I./src/include -L./lib -lraylib -lGL -lm -lpthread -ldl -lrt -lX11


cflags = -g3 -Wall -Wextra -Ilib/nn/include -Ilib/nn/libs
cc = gcc

make: lib/nn/build/libnn.a
	$(cc) $(cflags) $(source) $(ldflags) -o $(exec) lib/nn/build/libnn.a

lib/nn/build/libnn.a: lib/nn/include/nn.h lib/nn/src/nn.c
	cc -o lib/nn/nsb lib/nn/nsb.c && lib/nn/nsb lib/nn

clean:
	rm $(exec)
