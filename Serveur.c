#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <pthread.h>
#include "Utilitaire.h"

#define PORT 8080
#define MAX_CLIENTS 10

Client clients[MAX_CLIENTS];
int num_clients = 0;
pthread_mutex_t lock = PTHREAD_MUTEX_INITIALIZER;

void broadcast_message(const char *message, int sender_sock, const char *sender_name) {
    pthread_mutex_lock(&lock);
    char message_final[MAX_LEN + 50];
    snprintf(message_final, sizeof(message_final), "Client %d (%s): %s", sender_sock, sender_name, message);
    
    for (int i = 0; i < num_clients; i++) {
        if (clients[i].socket != sender_sock) {
            send(clients[i].socket, message_final, strlen(message_final), 0);
        }
    }
    pthread_mutex_unlock(&lock);
}

void *handle_client(void *arg) {
    int client_sock = *(int *)arg;
    char nom[MAX_LEN], buffer[MAX_LEN];

    // Réception du nom d'utilisateur
    if (recv(client_sock, nom, sizeof(nom), 0) <= 0) {
        perror("Erreur réception nom");
        close(client_sock);
        return NULL;
    }
    printf("Nom reçu du client : %s\n", nom);

    // Ajouter le client
    pthread_mutex_lock(&lock);
    clients[num_clients].socket = client_sock;
    strncpy(clients[num_clients].nom, nom, MAX_LEN);
    num_clients++;
    pthread_mutex_unlock(&lock);

    // Boucle de réception des messages
    while (1) {
        int bytes = recv(client_sock, buffer, sizeof(buffer) - 1, 0);
        if (bytes <= 0) {
            printf("Client %s déconnecté.\n", nom);
            break;
        }
        buffer[bytes] = '\0';
        broadcast_message(buffer, client_sock, nom);
    }

    close(client_sock);
    return NULL;
}

int main() {
    int server_sock, client_sock;
    struct sockaddr_in server_addr, client_addr;
    socklen_t addr_size;
    pthread_t thread;

    printf("Démarrage du serveur...\n");

    // Création de la socket
    server_sock = socket(AF_INET, SOCK_STREAM, 0);
    if (server_sock == -1) {
        perror("Erreur lors de la création de la socket");
        exit(1);
    }
    printf("Socket créée avec succès !\n");

    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(PORT);

    // Liaison de la socket au port
    if (bind(server_sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) == -1) {
        perror("Erreur bind");
        exit(1);
    }
    printf("Bind réussi sur le port %d !\n", PORT);

    // Mise en écoute
    if (listen(server_sock, MAX_CLIENTS) == -1) {
        perror("Erreur listen");
        exit(1);
    }
    printf("Serveur en attente de connexions sur le port %d...\n", PORT);

    while (1) {
        addr_size = sizeof(client_addr);
        client_sock = accept(server_sock, (struct sockaddr *)&client_addr, &addr_size);
        if (client_sock == -1) {
            perror("Erreur accept");
            continue;
        }
        printf("Nouveau client connecté !\n");

        // Création d'un thread pour gérer le client
        pthread_create(&thread, NULL, handle_client, &client_sock);
        pthread_detach(thread);
    }

    close(server_sock);
    return 0;
}
