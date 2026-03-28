#!/bin/bash

CC= gcc
CF= -c -Wextra -Wall
DF= -DDEBUG


src_files= $(shell ls ./*.c)
	
obj_files= $(src_files:.c=.o)

adder: $(obj_files)
	$(CC) -o adder $(obj_files) $(DF)

%.o: %.c $(shell ls ./*.h)
	$(CC) $(CF) $(DF) $<

clean:
	rm *.o
	rm adder
	clear

run:
	/.adder


