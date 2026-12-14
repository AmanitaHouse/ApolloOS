# Host compilation of production workbench/c/Touch.c.
# This Makefile is not the ApolloOS build.

CC ?= gcc
SRC ?= ../../../../workbench/c/Touch.c
SAN ?= -fsanitize=address,undefined -fno-omit-frame-pointer -g
CFLAGS := -std=c99 -Wall -Wextra -Wno-unused-parameter -Dmain=Touch_main -Ihost-include $(SAN)

.PHONY: run
run: touch-host
	./touch-host

touch-host: $(SRC) host_run.c host-include/host-prefix.h
	$(CC) $(CFLAGS) -c -o touch.o $(SRC)
	$(CC) -std=c99 -Wall -Wextra -Ihost-include $(SAN) -c -o host_run.o host_run.c
	$(CC) $(SAN) -o touch-host touch.o host_run.o
