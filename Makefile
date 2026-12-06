.PHONY: build run

build:
	g++ -std=c++17 src/*.cpp -o cocasse -lsfml-graphics -lsfml-window -lsfml-system

run: build
	./cocasse
