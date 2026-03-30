#!/bin/bash


runclient()
{
	echo "run_client begin"
	.././cadder &
	.././csub &
	.././cmulti &
	.././cdivide &
	.././cmodule &
	echo "run_client end"
}


#{
#	echo "run_server begin"
#	.././client
#	echo "run_server end"
#}
