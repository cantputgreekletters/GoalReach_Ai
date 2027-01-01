main:
	gcc src/main.c -Iincl -lraylib -lm -omain
train:
	gcc src/fast_train.c -Iincl -lraylib -lm -ofast_train
debug:
	gcc src/main.c -Iincl -lraylib -lm -Wall -Wextra -Wpedantic -g -O0 -o main

debug_train:
	gcc src/fast_train.c -Iincl -lraylib -lm -Wall -Wextra -Wpedantic -g -O0 -o train