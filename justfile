default: build run

build:
    gcc -Wall -Wextra -std=c11 -O2 src/*.c -o bin/main \
        -lraylib -lm -lpthread -ldl -lrt -lX11

run: build
    ./bin/main

debug:
    gcc -g -O0 src/*.c -o bin/debug -lraylib -lm -lpthread -ldl -lrt -lX11 \
        && gdb ./bin/debug

clean:
    rm -rf bin/
