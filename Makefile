.PHONY: run

lab: window.cpp physics.cpp physics.h constans.h Makefile
	g++ -std=c++17 -O2 window.cpp physics.cpp -o lab -lsfml-graphics -lsfml-window -lsfml-system

run: lab
	./lab

console: main.cpp console_body.cpp physics.cpp physics.h console_body.h constans.h Makefile
	g++ -std=c++14 -O2 main.cpp console_body.cpp physics.cpp -o console
