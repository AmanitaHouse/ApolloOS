CC = cc
CFLAGS = -std=c99 -Wall -Wextra -Wno-unused-parameter -Wno-pointer-sign -Wno-sign-compare \
	-Dmain=SetClock_main -include host-include/host-prefix.h -Ihost-include \
	-fsanitize=address,undefined -fno-omit-frame-pointer -g

.PHONY: run
run: setclock-host
	./setclock-host

setclock-host: setclock.o host_run.o
	$(CC) -fsanitize=address,undefined -fno-omit-frame-pointer -g -o $@ setclock.o host_run.o

setclock.o: ../../../../workbench/c/SetClock.c
	$(CC) $(CFLAGS) -c -o $@ ../../../../workbench/c/SetClock.c

host_run.o: host_run.c
	$(CC) -std=c99 -Wall -Wextra -Ihost-include -fsanitize=address,undefined -fno-omit-frame-pointer -g -c -o $@ host_run.c
