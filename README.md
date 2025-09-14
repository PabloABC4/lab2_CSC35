# Lab02 - CSC35: Cliente-Servidor TCP

Este projeto implementa uma aplicação cliente-servidor usando sockets TCP em C.

## Descrição

O projeto consiste em:
- **Server.c**: Servidor TCP multithreaded que aceita múltiplas conexões simultâneas
- **Client.c**: Cliente TCP que se conecta ao servidor e envia comandos

## Funcionalidades

### Comandos Suportados:
- `MyGet <filename>`: Solicita um arquivo do servidor
- `MyLastAccess`: Retorna o timestamp do último acesso do cliente
- `exit()`: Encerra a conexão

## Como Compilar

```bash
# Compilar o servidor
gcc -o server Server.c -lpthread

# Compilar o cliente
gcc -o client Client.c
```

## Como Executar

### 1. Executar o Servidor:
```bash
./server
```
O servidor ficará escutando na porta 8080.

### 2. Executar o Cliente:
```bash
./client localhost
```

## Exemplo de Uso

```
> MyGet arquivo.txt
> MyLastAccess
Last Access=2025-09-14 15:30:45
> exit()
```

## Características Técnicas

- **Porta**: 8080
- **Buffer**: 4096 bytes
- **Multithreading**: Servidor suporta múltiplos clientes simultaneamente
- **Protocolo**: TCP/IP

## Autor

Desenvolvido para a disciplina CSC35.
