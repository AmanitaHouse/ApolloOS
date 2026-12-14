# Host compilation of production workbench/c/Sort.c.
# This Makefile is not the ApolloOS build.

CC ?= gcc
SRC ?= ../../../../workbench/c/Sort.c
CFLAGS := -std=c99 -Wall -Wextra -Wno-unused-parameter -Dmain=Sort_main -Ihost-include

.PHONY: run
run: sort-host
	./sort-host

sort-host: $(SRC) host_run.c host-include/host-prefix.h
	$(CC) $(CFLAGS) -c -o sort.o $(SRC)
	$(CC) -std=c99 -Wall -Wextra -Ihost-include -c -o host_run.o host_run.c
	$(CC) -o sort-host sort.o host_run.o
