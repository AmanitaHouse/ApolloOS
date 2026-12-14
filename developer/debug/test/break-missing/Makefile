CC = cc
CFLAGS = -std=c99 -Wall -Wextra -Wno-unused-parameter -Dmain=Break_main \
	-include host-include/host-prefix.h -Ihost-include \
	-fsanitize=address,undefined -fno-omit-frame-pointer -g

.PHONY: run
run: break-host
	./break-host

break-host: break.o host_run.o
	$(CC) -fsanitize=address,undefined -fno-omit-frame-pointer -g -o $@ break.o host_run.o

break.o: ../../../../workbench/c/Break.c
	$(CC) $(CFLAGS) -c -o $@ ../../../../workbench/c/Break.c

host_run.o: host_run.c
	$(CC) -std=c99 -Wall -Wextra -Ihost-include -fsanitize=address,undefined -fno-omit-frame-pointer -g -c -o $@ host_run.c
