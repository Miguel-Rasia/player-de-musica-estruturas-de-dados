#include <stdio.h>
#include <stdlib.h>
#include "musica.h"

#define TAM_TEXTO 100

struct musica {
    char titulo[TAM_TEXTO];
    char artista[TAM_TEXTO];
    int duracao_segundos;
};

Musica *musica_criar(const char *titulo, const char *artista, int duracao_segundos)
{
    if (titulo == NULL || artista == NULL || titulo[0] == '\0' ||
        artista[0] == '\0' || duracao_segundos <= 0) {
        return NULL;
    }
    Musica *m = malloc(sizeof *m);
    if (m == NULL) {
        return NULL;
    }
    snprintf(m->titulo, sizeof m->titulo, "%s", titulo);
    snprintf(m->artista, sizeof m->artista, "%s", artista);
    m->duracao_segundos = duracao_segundos;
    return m;
}

const char *musica_titulo(const Musica *m)  { return m ? m->titulo : NULL; }
const char *musica_artista(const Musica *m) { return m ? m->artista : NULL; }
int musica_duracao(const Musica *m)         { return m ? m->duracao_segundos : -1; }

void musica_destruir(Musica *m)
{
    free(m);
}
