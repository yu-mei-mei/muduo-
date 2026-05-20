all: client server

client: tcp_cli.cc
	g++ -std=c++17 $^ -o $@ -I../source

server: tcp_srv.cc
	g++ -std=c++17 $^ -o $@ -I../source