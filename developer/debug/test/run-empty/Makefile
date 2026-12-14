CC = cc
CFLAGS = -std=c99 -Wall -Wextra -Wno-unused-parameter -Wno-pointer-sign \
	-Ihost-include -fsanitize=address,undefined -fno-omit-frame-pointer -g

.PHONY: run
run: run-host
	./run-host

run-host: run.o host_run.o
	$(CC) -fsanitize=address,undefined -fno-omit-frame-pointer -g -o $@ run.o host_run.o

run.o: ../../../../workbench/c/shellcommands/Run.c
	$(CC) $(CFLAGS) -c -o $@ ../../../../workbench/c/shellcommands/Run.c

host_run.o: host_run.c
	$(CC) $(CFLAGS) -c -o $@ host_run.c
