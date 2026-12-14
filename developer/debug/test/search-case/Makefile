# Host compilation of production workbench/c/Search.c against
# rom/dos/patternmatching.c. This Makefile is not the ApolloOS build.

CC ?= gcc
SRC ?= ../../../../workbench/c/Search.c
PAT ?= ../../../../rom/dos/patternmatching.c
CFLAGS := -std=c99 -Wall -Wextra -Wno-unused-parameter -Dmain=Search_main -Iinclude
PATFLAGS := -std=c99 -Wall -Wextra -Wno-unused-parameter -include host-include/host-pattern.h

.PHONY: run
run: search-host
	./search-host

search-host: $(SRC) $(PAT) host_run.c dosbase_host.c host-include/host-pattern.h include/dos/dos.h include/proto/dos.h include/proto/exec.h include/proto/locale.h
	$(CC) $(CFLAGS) -c -o search.o $(SRC)
	$(CC) -std=c99 -Wall -Wextra -Iinclude -c -o host_run.o host_run.c
	$(CC) $(PATFLAGS) -Ihost-include -c -o dosbase_host.o dosbase_host.c
	$(CC) $(PATFLAGS) -Ihost-include -c -o patternmatching.o $(PAT)
	$(CC) -o search-host search.o host_run.o dosbase_host.o patternmatching.o
