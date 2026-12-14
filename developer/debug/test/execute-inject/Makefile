CC = cc
CFLAGS = -std=c99 -Wall -Wextra -Wno-unused-parameter -Wno-pointer-sign \
	-Ihost-include -fsanitize=address,undefined -fno-omit-frame-pointer -g

.PHONY: run
run: execute-host
	./execute-host

execute-host: execute.o host_run.o
	$(CC) -fsanitize=address,undefined -fno-omit-frame-pointer -g -o $@ execute.o host_run.o

execute.o: ../../../../workbench/c/shellcommands/Execute.c
	$(CC) $(CFLAGS) -c -o $@ ../../../../workbench/c/shellcommands/Execute.c

host_run.o: host_run.c
	$(CC) $(CFLAGS) -c -o $@ host_run.c
