# Host compilation of production workbench/c/Copy.c.
# This Makefile is not the ApolloOS build.

CC ?= gcc
SRC ?= ../../../../workbench/c/Copy.c
SAN ?= -fsanitize=address,undefined -fno-omit-frame-pointer -g
CFLAGS := -std=c99 -Wall -Wextra -Wno-unused-parameter -Wno-pointer-sign -Wno-sign-compare \
	-D__MORPHOS__ -DAROS_PROCFUNC_INIT= -DAROS_PROCFUNC_EXIT=} \
	-Dmain=Copy_main -include host-include/host-prefix.h -Ihost-include $(SAN)

.PHONY: run
run: copy-host
	./copy-host

copy-host: $(SRC) host_run.c host-include/host-prefix.h
	$(CC) $(CFLAGS) -c -o copy.o $(SRC)
	$(CC) -std=c99 -Wall -Wextra -Ihost-include $(SAN) -c -o host_run.o host_run.c
	$(CC) $(SAN) -o copy-host copy.o host_run.o
