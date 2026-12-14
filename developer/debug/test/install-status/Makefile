CC = cc
CFLAGS = -std=c99 -Wall -Wextra -Wno-unused-parameter -Wno-pointer-sign \
	-Wno-unused-function -Dmain=Install_main -include host-include/host-prefix.h \
	-Ihost-include -fsanitize=address,undefined -fno-omit-frame-pointer -g

.PHONY: run
run: install-host
	./install-host

install-host: install.o host_run.o
	$(CC) -fsanitize=address,undefined -fno-omit-frame-pointer -g -o $@ install.o host_run.o

install.o: ../../../../workbench/c/Install.c
	$(CC) $(CFLAGS) -c -o $@ ../../../../workbench/c/Install.c

host_run.o: host_run.c
	$(CC) -std=c99 -Wall -Wextra -Ihost-include -fsanitize=address,undefined -fno-omit-frame-pointer -g -c -o $@ host_run.c
