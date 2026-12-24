main:
	gcc src/main.c -Iincl -lraylib -omain
debug:
	gcc src/main.c -Iincl -lraylib -lm -Wall -Wextra -Wpedantic -g -O0 -o main

debug_train:
	gcc src/fast_train.c -Iincl -lraylib -lm -Wall -Wextra -Wpedantic -g -O0 -o train