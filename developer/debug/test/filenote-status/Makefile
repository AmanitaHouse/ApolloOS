# Host compilation of production workbench/c/Filenote.c.
# This Makefile is not the ApolloOS build.

CC ?= gcc
SRC ?= ../../../../workbench/c/Filenote.c
SAN ?= -fsanitize=address,undefined -fno-omit-frame-pointer -g
CFLAGS := -std=c99 -Wall -Wextra -Wno-unused-parameter -Dmain=Filenote_main -Ihost-include $(SAN)

.PHONY: run
run: filenote-host
	./filenote-host

filenote-host: $(SRC) host_run.c host-include/host-prefix.h
	$(CC) $(CFLAGS) -c -o filenote.o $(SRC)
	$(CC) -std=c99 -Wall -Wextra -Ihost-include $(SAN) -c -o host_run.o host_run.c
	$(CC) $(SAN) -o filenote-host filenote.o host_run.o
