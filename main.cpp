#include "clock.hpp"

int main(int argc, char** argv) {
	if (argc != 2) return 1;
	int seconds = atoi(argv[1]);
	Clock c;
	c.timer(seconds);
}