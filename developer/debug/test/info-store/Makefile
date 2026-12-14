CC = cc
CFLAGS = -std=c99 -Wall -Wextra -Wno-unused-parameter -Wno-pointer-sign -Wno-sign-compare \
	-Dmain=Info_main -include host-include/host-prefix.h -Ihost-include \
	-I../../../../compiler/include -fsanitize=address,undefined -fno-omit-frame-pointer -g

.PHONY: run
run: info-host
	./info-host

info-host: info.o host_run.o
	$(CC) -fsanitize=address,undefined -fno-omit-frame-pointer -g -o $@ info.o host_run.o

info.o: ../../../../workbench/c/Info.c
	$(CC) $(CFLAGS) -c -o $@ ../../../../workbench/c/Info.c

host_run.o: host_run.c
	$(CC) -std=c99 -Wall -Wextra -Ihost-include -I../../../../compiler/include -fsanitize=address,undefined -fno-omit-frame-pointer -g -c -o $@ host_run.c
