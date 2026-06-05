CC = gcc
CFLAGS = -Wall -Wextra -I.
LDFLAGS =

SHARED_OBJ = shared/net_util.o
SERVER_OBJ = Server/main.o Server/command_handler.o Server/file_manager.o Server/file_sender.o $(SHARED_OBJ)
CLIENT_OBJ = Client/main.o Client/parser.o Client/network.o Client/file_receiver.o $(SHARED_OBJ)

all: server client

server: $(SERVER_OBJ)
	$(CC) -o server $(SERVER_OBJ) $(LDFLAGS)

client: $(CLIENT_OBJ)
	$(CC) -o client $(CLIENT_OBJ) $(LDFLAGS)

shared/net_util.o: shared/net_util.c shared/net_util.h shared/common.h shared/protocol.h
	$(CC) $(CFLAGS) -c -o $@ $<

Server/main.o: Server/main.c shared/common.h shared/protocol.h
	$(CC) $(CFLAGS) -c -o $@ $<

Server/command_handler.o: Server/command_handler.c Server/command_handler.h Server/file_manager.h Server/file_sender.h shared/net_util.h
	$(CC) $(CFLAGS) -c -o $@ $<

Server/file_manager.o: Server/file_manager.c Server/file_manager.h shared/net_util.h
	$(CC) $(CFLAGS) -c -o $@ $<

Server/file_sender.o: Server/file_sender.c Server/file_sender.h shared/net_util.h
	$(CC) $(CFLAGS) -c -o $@ $<

Client/main.o: Client/main.c shared/common.h shared/protocol.h shared/net_util.h Client/parser.h Client/network.h Client/file_receiver.h
	$(CC) $(CFLAGS) -c -o $@ $<

Client/parser.o: Client/parser.c Client/parser.h
	$(CC) $(CFLAGS) -c -o $@ $<

Client/network.o: Client/network.c Client/network.h shared/net_util.h
	$(CC) $(CFLAGS) -c -o $@ $<

Client/file_receiver.o: Client/file_receiver.c Client/file_receiver.h shared/net_util.h
	$(CC) $(CFLAGS) -c -o $@ $<

clean:
	rm -f Server/*.o Client/*.o shared/*.o server client

.PHONY: all clean server client
