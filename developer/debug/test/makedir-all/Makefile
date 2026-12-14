CC = cc
CFLAGS = -std=c99 -Wall -Wextra -Wno-unused-parameter -Dmain=MakeDir_main \
	-include host-include/host-prefix.h -Ihost-include \
	-fsanitize=address,undefined -fno-omit-frame-pointer -g

.PHONY: run
run: makedir-host
	./makedir-host

makedir-host: makedir.o host_run.o
	$(CC) -fsanitize=address,undefined -fno-omit-frame-pointer -g -o $@ makedir.o host_run.o

makedir.o: ../../../../workbench/c/MakeDir.c
	$(CC) $(CFLAGS) -c -o $@ ../../../../workbench/c/MakeDir.c

host_run.o: host_run.c
	$(CC) -std=c99 -Wall -Wextra -Ihost-include -fsanitize=address,undefined -fno-omit-frame-pointer -g -c -o $@ host_run.c
