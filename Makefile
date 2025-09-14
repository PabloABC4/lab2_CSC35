# Makefile para o projeto Cliente-Servidor TCP

CC = gcc
CFLAGS = -Wall -Wextra -std=c99
LIBS = -lpthread

# Alvos
SERVER = server
CLIENT = client
SERVER_SRC = Server.c
CLIENT_SRC = Client.c

# Regra padrão
all: $(SERVER) $(CLIENT)

# Compilar servidor
$(SERVER): $(SERVER_SRC)
	$(CC) $(CFLAGS) -o $(SERVER) $(SERVER_SRC) $(LIBS)

# Compilar cliente  
$(CLIENT): $(CLIENT_SRC)
	$(CC) $(CFLAGS) -o $(CLIENT) $(CLIENT_SRC)

# Limpar arquivos compilados
clean:
	rm -f $(SERVER) $(CLIENT)

# Executar servidor
run-server: $(SERVER)
	./$(SERVER)

# Executar cliente (localhost)
run-client: $(CLIENT)
	./$(CLIENT) localhost

.PHONY: all clean run-server run-client
