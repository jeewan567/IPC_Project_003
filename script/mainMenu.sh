#!/bin/bash
mainMenu()
{

echo "___Main Menu___"
echo "0. exit project"
echo "1. build server"
echo "2. build client"
echo "3. build vendors"
echo "4. run server"
echo "5. run client"
echo "_________________"

echo "entre your choise"
read choice

if [ $choice -ge 0 ] || [ $choice -le 5 ]
then 
	return $choice
else
	echo "Invalid choice"
	return 10
fi

}
