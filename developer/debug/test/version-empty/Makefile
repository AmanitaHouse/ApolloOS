CC = cc
CFLAGS = -std=c99 -Wall -Wextra -Wno-unused-parameter -Wno-pointer-sign -Wno-sign-compare \
	-Wno-unused-function -Dmain=Version_main -include host-include/host-prefix.h \
	-Ihost-include -fsanitize=address,undefined -fno-omit-frame-pointer -g

.PHONY: run
run: version-host
	./version-host

version-host: version.o host_run.o
	$(CC) -fsanitize=address,undefined -fno-omit-frame-pointer -g -o $@ version.o host_run.o

version.o: ../../../../workbench/c/Version.c
	$(CC) $(CFLAGS) -c -o $@ ../../../../workbench/c/Version.c

host_run.o: host_run.c
	$(CC) -std=c99 -Wall -Wextra -Ihost-include -fsanitize=address,undefined -fno-omit-frame-pointer -g -c -o $@ host_run.c
