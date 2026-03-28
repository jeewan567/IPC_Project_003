#!/bin/bash


build_cli()
{
	echo "build_cli server begin"
	
	if ( make -C ../Client )
	then 
		echo "Client build Successfully"
		mv ../Client/client ../
	else
		echo "server build failed"
		read
	fi
	
	echo "buildserver end"
}
