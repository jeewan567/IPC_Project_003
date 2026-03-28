#!/bin/bash


runserver()
{
	echo "run_server begin"
	mv serverfifo ../
	.././server
	echo "run_server end"
}
