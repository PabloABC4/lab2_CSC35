#include <sys/types.h>
#include <unistd.h>
#include <string.h>
#include <stdio.h>
#include <stdlib.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <netdb.h> 
#define SERVER_PORT 8080 //porta do servidor
#define BUFSIZE 4096     //tamanho do buffer

int main(int argc, char **argv)
{
    int c, s, bytes;
    char buf[BUFSIZE];      //buffer para receber o arquivo 
    char command[BUFSIZE];  //buffer para o terminal 

    struct hostent *h;          
    struct sockaddr_in server_addr; 

    //o usuário forneceu servidor? 
    if (argc != 2)
    {
        printf("Uso: client <server-name>\n");
        exit(-1);
    }

    h = gethostbyname(argv[1]); //buscar o IP do server 
    if (!h)
    {
        printf("gethostbyname falhou ao localizar %s", argv[1]);
        exit(-1);
    }

    //cria o socket 
    s = socket(PF_INET, SOCK_STREAM, IPPROTO_TCP);
    if (s < 0)
    {
        printf("Falha ao criar o socket\n");
        exit(-1);
    }


    //endereço do server 
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    memcpy(&server_addr.sin_addr.s_addr, h->h_addr, h->h_length);
    server_addr.sin_port = htons(SERVER_PORT); 

    //conectar ao server 
    c = connect(s, (struct sockaddr *)&server_addr, sizeof(server_addr));
    if (c < 0)
    {
        printf("Falha ao conectar ao servidor\n");
        exit(-1);
    }


    //manter o client ativo 
    while (1)
    {
        printf("> ");
        fgets(command, BUFSIZE, stdin); //recebe comando do terminal 
        command[strcspn(command, "\n")] = 0; 

        //comando é válido?
        if (strncmp(command, "MyGet ", 6) == 0)
        {
            //envia pro server
            write(s, command, strlen(command) + 1);
            while ((bytes = read(s, buf, BUFSIZE)) > 0)
            {
                write(1, buf, bytes); 
                if (bytes < BUFSIZE)
                { 
                    break;
                }
            }
        }
        else if (strcmp(command, "MyLastAccess") == 0)
        {
            //envia MyLastAccess para o server 
            write(s, command, strlen(command) + 1);
            while ((bytes = read(s, buf, BUFSIZE)) > 0)
            {
                write(1, buf, bytes); 
                if (bytes < BUFSIZE)
                {
                    break;
                }
            }
        }
        else if (strcmp(command, "exit()") == 0)
        {
            //fecha a conexão e sai 
            close(s);
            exit(0);
        }

    }

    return 0;
}
