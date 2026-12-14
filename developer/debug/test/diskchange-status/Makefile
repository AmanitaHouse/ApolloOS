CC = cc
CFLAGS = -std=c99 -Wall -Wextra -Wno-unused-parameter -Dmain=DiskChange_main \
	-include host-include/host-prefix.h -Ihost-include \
	-fsanitize=address,undefined -fno-omit-frame-pointer -g

.PHONY: run
run: diskchange-host
	./diskchange-host

diskchange-host: diskchange.o host_run.o
	$(CC) -fsanitize=address,undefined -fno-omit-frame-pointer -g -o $@ diskchange.o host_run.o

diskchange.o: ../../../../workbench/c/DiskChange.c
	$(CC) $(CFLAGS) -c -o $@ ../../../../workbench/c/DiskChange.c

host_run.o: host_run.c
	$(CC) -std=c99 -Wall -Wextra -Ihost-include -fsanitize=address,undefined -fno-omit-frame-pointer -g -c -o $@ host_run.c
