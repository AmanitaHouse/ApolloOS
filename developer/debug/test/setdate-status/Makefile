CC = cc
CFLAGS = -std=c99 -Wall -Wextra -Wno-unused-parameter -Wno-pointer-sign -Wno-sign-compare \
	-Dmain=SetDate_main -include host-include/host-prefix.h -Ihost-include \
	-fsanitize=address,undefined -fno-omit-frame-pointer -g

.PHONY: run
run: setdate-host
	./setdate-host

setdate-host: setdate.o host_run.o
	$(CC) -fsanitize=address,undefined -fno-omit-frame-pointer -g -o $@ setdate.o host_run.o

setdate.o: ../../../../workbench/c/SetDate.c
	$(CC) $(CFLAGS) -c -o $@ ../../../../workbench/c/SetDate.c

host_run.o: host_run.c
	$(CC) -std=c99 -Wall -Wextra -Ihost-include -fsanitize=address,undefined -fno-omit-frame-pointer -g -c -o $@ host_run.c
