#!/bin/bash

source ./mainMenu.sh
source ./server_build.sh
source ./client_build.sh
source ./vendor_build.sh
source ./exitscript.sh
source ./server_run.sh
source ./client_run.sh
source ./clean.sh
#cleanup


while true 
do
	mainMenu
	case $? in
		0)
			exitserver
			;;
		1)
			buildServer
			;;
		2)
			build_cli
			;;
		3)
			build_vendor
			;;
		4)
			runserver
			;;
		5)
			runclient
			;;
		*)
			echo "invalid choice"
	
	esac
done

