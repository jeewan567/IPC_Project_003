#!/bin/bash

CC= gcc
CF= -c -Wextra -Wall
DF= -DDEBUG


src_files= $(shell ls ./*.c)
	
obj_files= $(src_files:.c=.o)

client: $(obj_files)
	$(CC) -o client $(obj_files) $(DF)

%.o: %.c $(shell ls ./*.h)
	$(CC) $(CF) $(DF) $<

move:
	mv client ../

clean:
	rm *.o
	rm client
	clear

run:
	/.client


