# Host compilation of production workbench/c/Delete.c.
# This Makefile is not the ApolloOS build.

CC ?= gcc
SRC ?= ../../../../workbench/c/Delete.c
SAN ?= -fsanitize=address,undefined -fno-omit-frame-pointer -g
CFLAGS := -std=c99 -Wall -Wextra -Wno-unused-parameter -Dmain=Delete_main -Ihost-include $(SAN)

.PHONY: run
run: delete-host
	./delete-host

delete-host: $(SRC) host_run.c host-include/host-prefix.h
	$(CC) $(CFLAGS) -c -o delete.o $(SRC)
	$(CC) -std=c99 -Wall -Wextra -Ihost-include $(SAN) -c -o host_run.o host_run.c
	$(CC) $(SAN) -o delete-host delete.o host_run.o
