#!/bin/bash


build_vendor()
{
	echo "build_vendor  begin"
	
	if ( gcc -o vadder  ../vendors/vadder.c -DDEBUG )
	then 
		echo "vendor build Successfully"
		mv ../script/vadder ../
	else
		echo "vender build failed"
		read
	fi
	if ( gcc -o vsub  ../vendors/vsub.c -DDEBUG )
	then 
		echo "vendor build Successfully"
		mv ../script/vsub ../
	else
		echo "vender build failed"
		read
	fi
	if ( gcc -o vmulti  ../vendors/vmulti.c -DDEBUG )
	then 
		echo "vendor build Successfully"
		mv ../script/vmulti ../
	else
		echo "vender build failed"
		read
	fi
	if ( gcc -o vdivide  ../vendors/vdivide.c -DDEBUG )
	then 
		echo "vendor build Successfully"
		mv ../script/vdivide ../
	else
		echo "vender build failed"
		read
	fi
	if ( gcc -o vmodule  ../vendors/vmodule.c -DDEBUG )
	then 
		echo "vendor build Successfully"
		mv ../script/vmodule ../
	else
		echo "vender build failed"
		read
	fi
	
	echo "buildserver end"
}
