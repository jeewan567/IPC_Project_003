#!/bin/bash


build_cli()
{
	echo "build_cli server begin"
	
	if ( gcc -o cadder ../Client/cadder.c -DDEBUG )
	then 
		echo "Cadder build Successfully"
		mv ../script/cadder ../
	else
		echo "client build failed"
		read
	fi
	if ( gcc -o csub ../Client/csub.c -DDEBUG )
	then 
		echo "csub build Successfully"
		mv ../script/csub ../
	else
		echo "client build failed"
		read
	fi
	if ( gcc -o cmulti ../Client/cmulti.c -DDEBUG )
	then 
		echo "cmulti build Successfully"
		mv ../script/cmulti ../
	else
		echo "client build failed"
		read
	fi
	if ( gcc -o  cdivide ../Client/cdivide.c -DDEBUG )
	then 
		echo "cdevide build Successfully"
		mv ../script/cdivide ../
	else
		echo "client build failed"
		read
	fi
	if ( gcc -o cmodule ../Client/cmodule.c -DDEBUG )
	then 
		echo "csub build Successfully"
		mv ../script/cmodule ../
	else
		echo "client build failed"
		read
	fi
	
	echo "buildserver end"
}
