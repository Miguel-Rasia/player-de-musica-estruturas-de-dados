#include <stdlib.h>
#include "lista.h"

typedef struct node{
    struct node* previous;
    void* data;
    struct node* next;
} node;

struct lista{
    node* sentinela;
};

struct iterador{
    node *current;
    lista *playlist;
};

#pragma region Lista

lista * lista_Create(){

    lista *newList = malloc(sizeof(lista));
    node *sentinela = malloc(sizeof(node));
    
    if(newList == NULL || sentinela == NULL){
        free(newList);
        free(sentinela);
        return NULL;
    }
    sentinela->data = NULL;

    sentinela->previous = sentinela;
    sentinela->next = sentinela;

    newList->sentinela = sentinela;

    return newList;
}

void lista_Destroy(lista *playlist){

    while(playlist->sentinela->next != playlist->sentinela)
        lista_Pop_Back(playlist);

    free(playlist->sentinela);
    free(playlist);
}

int lista_IsEmpty(lista *playlist){

    if (playlist->sentinela->next == playlist->sentinela)
        return 1;
    else
        return 0;
}

int lista_Size(lista *playlist){

    int counter = 0;
    node *currentNode = playlist->sentinela->next;

    while(playlist->sentinela != currentNode){
        currentNode = currentNode->next;        
        counter++;
    }

    return counter;
}

int lista_Push_Front(lista *playlist, void *data){
    node *newNode = malloc(sizeof(node));
    if (newNode==NULL)
        return 0;
    
    newNode->data = data;

    newNode->next = playlist->sentinela->next;
    playlist->sentinela->next->previous = newNode;
    playlist->sentinela->next=newNode;
    newNode->previous = playlist->sentinela;
    
    return 1;
}

int lista_Push_Back(lista *playlist, void *data){
    node *newNode = malloc(sizeof(node));
    if (newNode==NULL)
        return 0;
    
    newNode->data = data;

    newNode->next = playlist->sentinela;
    newNode->previous = playlist->sentinela->previous;
    playlist->sentinela->previous->next = newNode;
    playlist->sentinela->previous = newNode;
   
    return 1;
}

int lista_Pop_Front(lista *playlist){

    if (lista_IsEmpty(playlist)==1)
        return 0;
    
    node *toBeRemoved = playlist->sentinela->next;

    playlist->sentinela->next->next->previous = playlist->sentinela;
    playlist->sentinela->next = playlist->sentinela->next->next;
    
    free(toBeRemoved);
    return 1;
}

int lista_Pop_Back(lista *playlist){

    if (lista_IsEmpty(playlist)==1)
        return 0;

    node *toBeRemoved = playlist->sentinela->previous;

    playlist->sentinela->previous->previous->next = playlist->sentinela;
    playlist->sentinela->previous = playlist->sentinela->previous->previous;
    
    free(toBeRemoved);
    return 1;
}

void * lista_Front(lista *playlist){

    if (lista_IsEmpty(playlist) == 1)
        return NULL;

    return playlist->sentinela->next->data;
}

void * lista_Back(lista *playlist){

    if (lista_IsEmpty(playlist) == 1)
        return NULL;

    return playlist->sentinela->previous->data;
}
#pragma endregion


#pragma region Iterador

iterador * iterador_Create(lista *playlist){

    iterador *newIter = malloc(sizeof(iterador));

    if (playlist == NULL || newIter == NULL){
        free(newIter);
        return NULL;
    }

    newIter->current = playlist->sentinela->next;
    newIter->playlist = playlist;

    return newIter;
}

int iterador_Next(iterador *iter){

    if (iter == NULL || lista_IsEmpty(iter->playlist))
    return 0;

    iter->current = iter->current->next;

    if(iter->current == iter->playlist->sentinela){
        iter->current = iter->current->next;
    }
    return 1;
}

int iterador_Previous(iterador *iter){

    if (iter == NULL || lista_IsEmpty(iter->playlist))
    return 0;

    iter->current = iter->current->previous;

    if(iter->current == iter->playlist->sentinela){
        iter->current = iter->current->previous;
    }
    return 1;
}

void * iterador_Get(iterador *iter){

    if (iter == NULL)
        return NULL;

    return iter->current->data;
}

void iterador_Destroy(iterador *iter){
    free(iter);    
}

#pragma endregion