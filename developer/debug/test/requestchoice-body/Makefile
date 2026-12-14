CC = cc
CFLAGS = -std=c99 -Wall -Wextra -Wno-unused-parameter -Wno-pointer-sign -Wno-sign-compare \
	-Dmain=RequestChoice_main -include host-include/host-prefix.h -Ihost-include \
	-fsanitize=address,undefined -fno-omit-frame-pointer -g

.PHONY: run
run: requestchoice-host
	./requestchoice-host

requestchoice-host: requestchoice.o host_run.o
	$(CC) -fsanitize=address,undefined -fno-omit-frame-pointer -g -o $@ requestchoice.o host_run.o

requestchoice.o: ../../../../workbench/c/RequestChoice.c
	$(CC) $(CFLAGS) -c -o $@ ../../../../workbench/c/RequestChoice.c

host_run.o: host_run.c
	$(CC) -std=c99 -Wall -Wextra -Ihost-include -fsanitize=address,undefined -fno-omit-frame-pointer -g -c -o $@ host_run.c
