#!/bin/bash


build_vendor()
{
	echo "build_vendor  begin"
	
	if ( make -C ../vendors )
	then 
		echo "vendor build Successfully"
		mv ../vendors/adder ../
	else
		echo "vender build failed"
		read
	fi
	
	echo "buildserver end"
}
