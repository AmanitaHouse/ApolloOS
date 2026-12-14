CC = cc
CFLAGS = -std=c99 -Wall -Wextra -Wno-unused-parameter -Wno-pointer-sign \
	-Ihost-include -fsanitize=address,undefined -fno-omit-frame-pointer -g

.PHONY: run
run: alias-host
	./alias-host

alias-host: alias.o host_run.o
	$(CC) -fsanitize=address,undefined -fno-omit-frame-pointer -g -o $@ alias.o host_run.o

alias.o: ../../../../workbench/c/shellcommands/Alias.c
	$(CC) $(CFLAGS) -c -o $@ ../../../../workbench/c/shellcommands/Alias.c

host_run.o: host_run.c
	$(CC) -std=c99 -Wall -Wextra -Ihost-include -fsanitize=address,undefined -fno-omit-frame-pointer -g -c -o $@ host_run.c
