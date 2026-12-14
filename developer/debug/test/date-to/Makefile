# Host compilation of production workbench/c/Date.c.
# This Makefile is not the ApolloOS build.

CC ?= gcc
SRC ?= ../../../../workbench/c/Date.c
SAN ?= -fsanitize=address,undefined -fno-omit-frame-pointer -g
CFLAGS := -std=c99 -Wall -Wextra -Wno-unused-parameter -Dmain=Date_main -Ihost-include $(SAN)

.PHONY: run
run: date-host
	./date-host

date-host: $(SRC) host_run.c host-include/host-prefix.h
	$(CC) $(CFLAGS) -c -o date.o $(SRC)
	$(CC) -std=c99 -Wall -Wextra -Ihost-include $(SAN) -c -o host_run.o host_run.c
	$(CC) $(SAN) -o date-host date.o host_run.o
