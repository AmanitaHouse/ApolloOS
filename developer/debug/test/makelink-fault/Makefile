CC = cc
CFLAGS = -std=c99 -Wall -Wextra -Wno-unused-parameter -Wno-pointer-sign \
	-Dmain=MakeLink_main -include host-include/host-prefix.h -Ihost-include \
	-fsanitize=address,undefined -fno-omit-frame-pointer -g

.PHONY: run
run: makelink-host
	./makelink-host

makelink-host: makelink.o host_run.o
	$(CC) -fsanitize=address,undefined -fno-omit-frame-pointer -g -o $@ makelink.o host_run.o

makelink.o: ../../../../workbench/c/MakeLink.c
	$(CC) $(CFLAGS) -c -o $@ ../../../../workbench/c/MakeLink.c

host_run.o: host_run.c
	$(CC) -std=c99 -Wall -Wextra -Ihost-include -fsanitize=address,undefined -fno-omit-frame-pointer -g -c -o $@ host_run.c
