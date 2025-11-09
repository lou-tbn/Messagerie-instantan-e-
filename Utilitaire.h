#ifndef UTILITAIRE_H
#define UTILITAIRE_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LEN 100
#define FILE_NAME "clients.txt"

// Structure pour un message dans une liste doublement chaînée
typedef struct Message {
    char contenu[MAX_LEN];
    struct Message *precedent;
    struct Message *suivant;
} Message;

// Structure pour un client
typedef struct {
    int socket;
    char nom[MAX_LEN];
    Message *messages; // Liste chaînée des messages
} Client;

// Fonctions de gestion des messages
Message *ajouter_message(Client *client, const char *contenu);
void supprimer_messages(Client *client);

// Gestion des utilisateurs
int verifier_utilisateur(const char *nom, const char *mot_de_passe);
void enregistrer_utilisateur(const char *nom, const char *mot_de_passe);

#endif
