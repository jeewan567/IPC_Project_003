#!/bin/bash

CC= gcc
CF= -c -Wextra -Wall
DF= -DDEBUG


src_files= $(shell ls ./*.c)
	
obj_files= $(src_files:.c=.o)

cadder: $(obj_files)
	$(CC) -o cadder $(obj_files) $(DF)

%.o: %.c $(shell ls ./*.h)
	$(CC) $(CF) $(DF) $<

move:
	mv cadder ../

clean:
	rm *.o
	rm cadder
	clear

run:
	/.client


