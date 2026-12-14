CC = cc
CFLAGS = -std=c99 -Wall -Wextra -Wno-unused-parameter -Wno-pointer-sign \
	-Wno-unused-function -Ihost-include -fsanitize=address,undefined -fno-omit-frame-pointer -g

.PHONY: run
run: resident-host
	./resident-host

resident-host: resident.o host_run.o
	$(CC) -fsanitize=address,undefined -fno-omit-frame-pointer -g -o $@ resident.o host_run.o

resident.o: ../../../../workbench/c/shellcommands/Resident.c
	$(CC) $(CFLAGS) -c -o $@ ../../../../workbench/c/shellcommands/Resident.c

host_run.o: host_run.c
	$(CC) $(CFLAGS) -c -o $@ host_run.c
