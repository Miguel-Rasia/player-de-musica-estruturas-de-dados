#include <stdint.h>
#include <stdlib.h>
#include "fila.h"

#define CAPACIDADE_INICIAL 8

struct fila {
    void **v;
    size_t capacidade;
    size_t inicio;
    size_t tamanho;
};

Fila *fila_criar(void)
{
    Fila *f = malloc(sizeof *f);
    if (f == NULL) {
        return NULL;
    }
    f->v = malloc(CAPACIDADE_INICIAL * sizeof *f->v);
    if (f->v == NULL) {
        free(f);
        return NULL;
    }
    f->capacidade = CAPACIDADE_INICIAL;
    f->inicio = 0;
    f->tamanho = 0;
    return f;
}

/* Dobra a capacidade "desenrolando" a fila circular no novo array. */
static int fila_crescer(Fila *f)
{
    if (f->capacidade > SIZE_MAX / 2 / sizeof *f->v) {
        return 0;
    }
    size_t nova = f->capacidade * 2;
    void **novo = malloc(nova * sizeof *novo);
    if (novo == NULL) {
        return 0;
    }
    for (size_t i = 0; i < f->tamanho; i++) {
        novo[i] = f->v[(f->inicio + i) % f->capacidade];
    }
    free(f->v);
    f->v = novo;
    f->inicio = 0;
    f->capacidade = nova;
    return 1;
}

int fila_enfileirar(Fila *f, void *item)
{
    if (f == NULL || item == NULL) {
        return 0;
    }
    if (f->tamanho == f->capacidade && !fila_crescer(f)) {
        return 0;
    }
    f->v[(f->inicio + f->tamanho) % f->capacidade] = item;
    f->tamanho++;
    return 1;
}

void *fila_desenfileirar(Fila *f)
{
    if (fila_vazia(f)) {
        return NULL;
    }
    void *item = f->v[f->inicio];
    f->inicio = (f->inicio + 1) % f->capacidade;
    f->tamanho--;
    return item;
}

void *fila_frente(const Fila *f)
{
    if (fila_vazia(f)) {
        return NULL;
    }
    return f->v[f->inicio];
}

int fila_vazia(const Fila *f)
{
    return f == NULL || f->tamanho == 0;
}

size_t fila_tamanho(const Fila *f)
{
    return f == NULL ? 0 : f->tamanho;
}

void fila_destruir(Fila *f)
{
    if (f != NULL) {
        free(f->v);
        free(f);
    }
}
