#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <sys/fcntl.h>
#include <sys/types.h>
#include <pthread.h>
#include <time.h>

#define SERVER_PORT 8080 
#define BUF_SIZE 4096    
#define QUEUE_SIZE 10    

typedef struct
{
   int socket;
   struct sockaddr_in client_addr;
   time_t last_access;
} ClientData;


//chamada em uma nova thread para cada cliente 
void *handle_client(void *arg)
{
   ClientData *client_data = (ClientData *)arg;
   int sa = client_data->socket; 
   char buf[BUF_SIZE];           
   int fd, bytes;


   while (1)
   { //loop para receber múltiplos comandos do mesmo cliente
      bytes = read(sa, buf, BUF_SIZE);
      if (bytes <= 0)
      {
         break; 
      }

      buf[bytes] = '\0';  

      //comando "MyGet" 
      if (strncmp(buf, "MyGet ", 6) == 0)
      {
         char *file_name = buf + 6;  
         fd = open(file_name, O_RDONLY);
         if (fd < 0)
         {
            //arquivo não encontrado
            snprintf(buf, BUF_SIZE, "Error: File not found\n");
            write(sa, buf, strlen(buf));  
         }
         else
         {
            while ((bytes = read(fd, buf, BUF_SIZE)) > 0)
            {
               write(sa, buf, bytes);  
            }
            close(fd);  
         }
      }
      //comando "MyLastAccess" 
      else if (strcmp(buf, "MyLastAccess") == 0)
      {
         char last_access_str[BUF_SIZE];
         if (client_data->last_access == 0)
         {
            snprintf(last_access_str, BUF_SIZE, "Last Access=Null\n");
         }
         else
         {
            struct tm *lt = localtime(&client_data->last_access);
            strftime(last_access_str, sizeof(last_access_str), "Last Access=%Y-%m-%d %H:%M:%S\n", lt);
         }
         write(sa, last_access_str, strlen(last_access_str));  
      }
      //comando "exit()" 
      else if (strcmp(buf, "exit()") == 0)
      {
         break;  
      }
      //comando inválido 
      else
      {
         snprintf(buf, BUF_SIZE, "Error: Invalid command\n");
         write(sa, buf, strlen(buf));  
      }
      time(&client_data->last_access);  //atualiza o horário do último acesso
   }

   //fecha a conexão e libera a memória reservada para o cliente 
   close(sa);
   free(client_data);
   return NULL;
}


int main(int argc, char *argv[])
{
   int s, b, l, sa, on = 1;

   struct sockaddr_in channel;     //endereço do server
   struct sockaddr_in client_addr; //endereço do client

   pthread_t thread;
   socklen_t client_len = sizeof(client_addr);  
   memset(&channel, 0, sizeof(channel));

   channel.sin_family = AF_INET;
   channel.sin_addr.s_addr = htonl(INADDR_ANY);
   channel.sin_port = htons(SERVER_PORT);

   s = socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);  
   if (s < 0)
   {
      printf("Socket call failed");
      exit(-1);
   }

   setsockopt(s, SOL_SOCKET, SO_REUSEADDR, (char *)&on, sizeof(on));

   b = bind(s, (struct sockaddr *)&channel, sizeof(channel));
   if (b < 0)
   {
      printf("Bind failed");
      exit(-1);
   }

   l = listen(s, QUEUE_SIZE);  
   if (l < 0)
   {
      printf("Listen failed");
      exit(-1);
   }
   printf("Server is listening on port %d\n", SERVER_PORT);

   while (1)
   {
      sa = accept(s, (struct sockaddr *)&client_addr, &client_len);  
      if (sa < 0)
      {
         printf("Accept failed");
         continue;  //continua no loop em caso de falha na conexão
      }

      //aloca dados para o cliente e inicia uma nova thread  
      ClientData *client_data = (ClientData *)malloc(sizeof(ClientData));  
      client_data->socket = sa;
      client_data->client_addr = client_addr;
      client_data->last_access = 0;

      pthread_create(&thread, NULL, handle_client, client_data);  //cria thread
      pthread_detach(thread);                                     
   }

   close(s);  //fecha o socket principal
   return 0;
}
