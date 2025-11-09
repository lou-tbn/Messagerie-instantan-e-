
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "Utilitaire.h"

// Ajouter un message à la liste du client
Message *ajouter_message(Client *client, const char *contenu) {
    Message *nouveau = (Message *)malloc(sizeof(Message));
    if (!nouveau) return NULL;
    strncpy(nouveau->contenu, contenu, MAX_LEN);
    nouveau->precedent = NULL;
    nouveau->suivant = client->messages;
    if (client->messages) {
        client->messages->precedent = nouveau;
    }
    client->messages = nouveau;
    return nouveau;
}

// Supprimer tous les messages d'un client
void supprimer_messages(Client *client) {
    Message *courant = client->messages;
    while (courant) {
        Message *suivant = courant->suivant;
        free(courant);
        courant = suivant;
    }
    client->messages = NULL;
}