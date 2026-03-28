#!/bin/bash


buildServer()
{
	echo "build server begin"
	
	if ( make -C ../Server )
	then 
		echo "server build Successfully"
		mv ../Server/server ../
	else
		echo "server build failed"
		exit 0
		read
	fi
	
	echo "buildserver end"
}
