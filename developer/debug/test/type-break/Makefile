# Host compilation of production workbench/c/Type.c.
# This Makefile is not the ApolloOS build.

CC ?= gcc
SRC ?= ../../../../workbench/c/Type.c
SAN ?= -fsanitize=address,undefined -fno-omit-frame-pointer -g
CFLAGS := -std=c99 -Wall -Wextra -Wno-unused-parameter -Dmain=Type_main -Ihost-include $(SAN)

.PHONY: run
run: type-host
	./type-host

type-host: $(SRC) host_run.c host-include/host-prefix.h
	$(CC) $(CFLAGS) -c -o type.o $(SRC)
	$(CC) -std=c99 -Wall -Wextra -Ihost-include $(SAN) -c -o host_run.o host_run.c
	$(CC) $(SAN) -o type-host type.o host_run.o
