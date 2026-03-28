#!/bin/bash

CC= gcc
CF= -c -Wextra -Wall
DF= -DDEBUG


src_files= $(shell ls ./*.c)
	
obj_files= $(src_files:.c=.o)

server: $(obj_files)
	$(CC) -o server $(obj_files) $(DF)

%.o: %.c $(shell ls ./*.h)
	$(CC) $(CF) $(DF) $<

clean:
	rm *.o
	rm server
	clear

run:
	/.server


