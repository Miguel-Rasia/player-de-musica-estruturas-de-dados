#include <stdlib.h>
#include "lista.h"

typedef struct no {
    struct no *anterior;
    void *dado;
    struct no *proximo;
} No;

struct lista {
    No *sentinela;
    size_t tamanho;
};

struct iterador {
    Lista *lista;
    No *atual; /* == lista->sentinela quando nao ha posicao */
};

/* ---- auxiliares internas (evitam repetir logica de encadeamento) ---- */

/* Insere um novo no com 'dado' imediatamente antes de 'pos'. */
static No *inserir_antes(Lista *l, No *pos, void *dado)
{
    if (dado == NULL) {
        return NULL;
    }
    No *novo = malloc(sizeof *novo);
    if (novo == NULL) {
        return NULL;
    }
    novo->dado = dado;
    novo->proximo = pos;
    novo->anterior = pos->anterior;
    pos->anterior->proximo = novo;
    pos->anterior = novo;
    l->tamanho++;
    return novo;
}

/* Desencadeia e libera 'no' (que nunca e a sentinela); devolve seu dado. */
static void *remover_no(Lista *l, No *no)
{
    void *dado = no->dado;
    no->anterior->proximo = no->proximo;
    no->proximo->anterior = no->anterior;
    free(no);
    l->tamanho--;
    return dado;
}

/* ------------------------------ Lista ------------------------------ */

Lista *lista_criar(void)
{
    Lista *l = malloc(sizeof *l);
    if (l == NULL) {
        return NULL;
    }
    l->sentinela = malloc(sizeof *l->sentinela);
    if (l->sentinela == NULL) {
        free(l);
        return NULL;
    }
    l->sentinela->dado = NULL;
    l->sentinela->anterior = l->sentinela;
    l->sentinela->proximo = l->sentinela;
    l->tamanho = 0;
    return l;
}

void lista_destruir(Lista *l)
{
    if (l == NULL) {
        return;
    }
    while (!lista_vazia(l)) {
        lista_remover_fim(l);
    }
    free(l->sentinela);
    free(l);
}

int lista_vazia(const Lista *l)
{
    return l == NULL || l->tamanho == 0;
}

size_t lista_tamanho(const Lista *l)
{
    return l == NULL ? 0 : l->tamanho;
}

int lista_inserir_inicio(Lista *l, void *item)
{
    if (l == NULL) {
        return 0;
    }
    return inserir_antes(l, l->sentinela->proximo, item) != NULL;
}

int lista_inserir_fim(Lista *l, void *item)
{
    if (l == NULL) {
        return 0;
    }
    return inserir_antes(l, l->sentinela, item) != NULL;
}

void *lista_remover_inicio(Lista *l)
{
    if (lista_vazia(l)) {
        return NULL;
    }
    return remover_no(l, l->sentinela->proximo);
}

void *lista_remover_fim(Lista *l)
{
    if (lista_vazia(l)) {
        return NULL;
    }
    return remover_no(l, l->sentinela->anterior);
}

void *lista_inicio(const Lista *l)
{
    return lista_vazia(l) ? NULL : l->sentinela->proximo->dado;
}

void *lista_fim(const Lista *l)
{
    return lista_vazia(l) ? NULL : l->sentinela->anterior->dado;
}

/* ----------------------------- Iterador ---------------------------- */

Iterador *iterador_criar(Lista *l)
{
    if (l == NULL) {
        return NULL;
    }
    Iterador *it = malloc(sizeof *it);
    if (it == NULL) {
        return NULL;
    }
    it->lista = l;
    it->atual = l->sentinela->proximo; /* primeiro, ou sentinela se vazia */
    return it;
}

void iterador_destruir(Iterador *it)
{
    free(it);
}

void *iterador_atual(const Iterador *it)
{
    return it == NULL ? NULL : it->atual->dado; /* sentinela tem dado NULL */
}

int iterador_proximo(Iterador *it)
{
    if (it == NULL || lista_vazia(it->lista)) {
        return 0;
    }
    it->atual = it->atual->proximo;
    if (it->atual == it->lista->sentinela) { /* pula a sentinela */
        it->atual = it->atual->proximo;
    }
    return 1;
}

int iterador_anterior(Iterador *it)
{
    if (it == NULL || lista_vazia(it->lista)) {
        return 0;
    }
    it->atual = it->atual->anterior;
    if (it->atual == it->lista->sentinela) { /* pula a sentinela */
        it->atual = it->atual->anterior;
    }
    return 1;
}

int iterador_inserir_antes(Iterador *it, void *item)
{
    if (it == NULL) {
        return 0;
    }
    int estava_sem_posicao = (it->atual == it->lista->sentinela);
    No *novo = inserir_antes(it->lista, it->atual, item);
    if (novo == NULL) {
        return 0;
    }
    if (estava_sem_posicao) {
        it->atual = novo;
    }
    return 1;
}

void *iterador_remover(Iterador *it)
{
    if (it == NULL || it->atual == it->lista->sentinela) {
        return NULL;
    }
    No *proximo = it->atual->proximo;
    void *dado = remover_no(it->lista, it->atual);
    if (proximo == it->lista->sentinela) { /* era o ultimo: volta ao primeiro */
        proximo = proximo->proximo;        /* (sentinela se a lista esvaziou) */
    }
    it->atual = proximo;
    return dado;
}
