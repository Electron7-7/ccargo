.PHONY: all release debug

all: debug release

debug:
	clang++ -std=c++26 -g -O0 -I=src/ -DCCARGO_DEBUG -o target/debug/build/ccargo/main.o -c src/main.cpp
	clang++ -o target/debug/ccargo target/debug/build/ccargo/main.o

release:
	clang++ -std=c++26 -I=src/ -o target/release/build/ccargo/main.o -c src/main.cpp
	clang++ -o target/release/ccargo target/release/build/ccargo/main.o
