#!/usr/bin/zsh

# zsh muss installiert sein: sudo apt-get install zsh

CRASHED=0
MAX_LEN=100

while [ $CRASHED -eq 0 ] 
do
	# COUNT=`shuf -i 1-100 | tail -n1`
	COUNT=$(( $RANDOM % 100 + 1 ))
	PAYLOAD=`dd if=/dev/urandom bs=1 count=$COUNT` 2> /dev/null
	echo -n "$PAYLOAD" | ./afl_server stdin > /dev/null
	CRASHED=`echo $?`
	if [ $CRASHED -ne 0 ]
	then
		echo -n "$PAYLOAD" > last_request.bin
		echo "CRASHED with input '$PAYLOAD'"
	fi
	echo -n .
done
