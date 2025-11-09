#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <pthread.h>
#include "Utilitaire.h"

#define SERVER_IP "127.0.0.1"
#define PORT 8080

volatile int bloque_affichage = 0;

void *recevoir_messages(void *sock) {
    int socket_client = *(int *)sock;
    char buffer[MAX_LEN];
    while (1) {
        int bytes = recv(socket_client, buffer, sizeof(buffer) - 1, 0);
        if (bytes <= 0) {
            printf("Déconnecté du serveur.\n");
            close(socket_client);
            exit(0);
        }
        buffer[bytes] = '\0';
        if (!bloque_affichage) {
            printf("\n%s\n> ", buffer);
            fflush(stdout);
        }
    }
}

int main() {
    int socket_client;
    struct sockaddr_in serveur_addr;
    char nom[MAX_LEN], message[MAX_LEN];
    printf("Nom d'utilisateur: ");
    fgets(nom, MAX_LEN, stdin);
    nom[strcspn(nom, "\n")] = '\0';
    socket_client = socket(AF_INET, SOCK_STREAM, 0);
    serveur_addr.sin_family = AF_INET;
    serveur_addr.sin_port = htons(PORT);
    inet_pton(AF_INET, SERVER_IP, &serveur_addr.sin_addr);
    connect(socket_client, (struct sockaddr *)&serveur_addr, sizeof(serveur_addr));
    send(socket_client, nom, strlen(nom), 0);
    pthread_t thread_recv;
    pthread_create(&thread_recv, NULL, recevoir_messages, &socket_client);
    while (1) {
        printf("> ");
        fgets(message, sizeof(message), stdin);
        message[strcspn(message, "\n")] = '\0';
        send(socket_client, message, strlen(message), 0);
    }
    close(socket_client);
    return 0;
}