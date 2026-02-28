all:

	# AFL_USE_ASAN=1 afl-clang -m32 -g echo_server.c httplib.c -o afl_server
	AFL_USE_ASAN=1 afl-clang -O0 -g src/echo_server.c src/httplib.c src/request/request.c src/httpfile/httpfile.c src/response/response.c src/authentication/authentication.c src/base64/base64.c -o afl_server -lcrypto
	# afl installieren: sudo apt-get install afl++
	# Vorsicht! Das muss als root ausgeführt werden (z.B. sudo -i vorab):
	# echo core >/proc/sys/kernel/core_pattern
