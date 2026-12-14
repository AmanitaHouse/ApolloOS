# Host compilation of production workbench/c/Search.c.
# This Makefile is not the ApolloOS build.

CC ?= gcc
SRC ?= ../../../../workbench/c/Search.c
CFLAGS := -std=c99 -Wall -Wextra -Wno-unused-parameter -Dmain=Search_main -Iinclude

.PHONY: run
run: search-host
	./search-host

search-host: $(SRC) host_run.c include/dos/dos.h include/proto/dos.h include/proto/exec.h include/proto/locale.h
	$(CC) $(CFLAGS) -c -o search.o $(SRC)
	$(CC) -std=c99 -Wall -Wextra -Iinclude -c -o host_run.o host_run.c
	$(CC) -o search-host search.o host_run.o
