CC := gcc

SERVER_TARGET := fserver
CLIENT_TARGET := fclient

all : $(SERVER_TARGET) $(CLIENT_TARGET)

ioutils.o : ioutils.c
	$(CC) -c ioutils.c -o ioutils.o

$(SERVER_TARGET) : server.c ioutils.o
	$(CC) server.c ioutils.o -o $(SERVER_TARGET) -lpthread

$(CLIENT_TARGET) :  client.c ioutils.o
	$(CC) client.c ioutils.o -o $(CLIENT_TARGET)

.PHONY : clean
clean :
	@rm -f $(SERVER_TARGET) $(CLIENT_TARGET) ioutils.o
