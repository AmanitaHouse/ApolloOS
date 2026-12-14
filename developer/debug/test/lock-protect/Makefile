CC = cc
CFLAGS = -std=c99 -Wall -Wextra -Wno-unused-parameter -Wno-pointer-sign -Wno-sign-compare \
	-Dmain=Lock_main -include host-include/host-prefix.h -Ihost-include \
	-fsanitize=address,undefined -fno-omit-frame-pointer -g

.PHONY: run
run: lock-host
	./lock-host

lock-host: lock.o host_run.o
	$(CC) -fsanitize=address,undefined -fno-omit-frame-pointer -g -o $@ lock.o host_run.o

lock.o: ../../../../workbench/c/Lock.c
	$(CC) $(CFLAGS) -c -o $@ ../../../../workbench/c/Lock.c

host_run.o: host_run.c
	$(CC) -std=c99 -Wall -Wextra -Ihost-include -fsanitize=address,undefined -fno-omit-frame-pointer -g -c -o $@ host_run.c
