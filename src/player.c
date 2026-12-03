#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "player.h"
#include "lista.h"
#include "fila.h"

struct player {
    Lista *playlist;
    Iterador *posicao;  /* posicao atual dentro da playlist */
    Fila *fila;         /* "tocar em seguida" (guarda ponteiros; nao e dona) */
    Musica *tocando;    /* musica em reproducao (pode ter vindo da fila) */
};

static void imprimir_musica(const char *prefixo, const Musica *m)
{
    int d = musica_duracao(m);
    printf("%s%s - %s (%02d:%02d)\n", prefixo, musica_titulo(m),
           musica_artista(m), d / 60, d % 60);
}

Player *player_criar(void)
{
    Player *p = calloc(1, sizeof *p);
    if (p == NULL) {
        return NULL;
    }
    p->playlist = lista_criar();
    p->fila = fila_criar();
    p->posicao = p->playlist ? iterador_criar(p->playlist) : NULL;
    if (p->playlist == NULL || p->fila == NULL || p->posicao == NULL) {
        player_destruir(p);
        return NULL;
    }
    return p;
}

void player_destruir(Player *p)
{
    if (p == NULL) {
        return;
    }
    iterador_destruir(p->posicao);
    fila_destruir(p->fila);
    if (p->playlist != NULL) {
        Musica *m;
        while ((m = lista_remover_inicio(p->playlist)) != NULL) {
            musica_destruir(m);
        }
        lista_destruir(p->playlist);
    }
    free(p);
}

int player_adicionar(Player *p, Musica *m)
{
    if (p == NULL || m == NULL || !lista_inserir_fim(p->playlist, m)) {
        return 0;
    }
    if (iterador_atual(p->posicao) == NULL) { /* playlist estava vazia */
        iterador_proximo(p->posicao);         /* posiciona na primeira musica */
    }
    return 1;
}

int player_carregar_arquivo(Player *p, const char *caminho)
{
    if (p == NULL || caminho == NULL) {
        return -1;
    }
    FILE *f = fopen(caminho, "r");
    if (f == NULL) {
        return -1;
    }
    char linha[512], titulo[100], artista[100];
    int segundos, carregadas = 0;
    while (fgets(linha, sizeof linha, f) != NULL) {
        if (sscanf(linha, " %99[^;];%99[^;];%d", titulo, artista, &segundos) == 3) {
            Musica *m = musica_criar(titulo, artista, segundos);
            if (m != NULL && player_adicionar(p, m)) {
                carregadas++;
            } else {
                musica_destruir(m);
            }
        }
    }
    fclose(f);
    return carregadas;
}

int player_tocar(Player *p)
{
    if (p == NULL || lista_vazia(p->playlist)) {
        return 0;
    }
    p->tocando = iterador_atual(p->posicao);
    imprimir_musica("Tocando agora: ", p->tocando);
    return 1;
}

int player_proxima(Player *p)
{
    if (p == NULL || lista_vazia(p->playlist)) {
        return 0;
    }
    Musica *da_fila = fila_desenfileirar(p->fila);
    if (da_fila != NULL) {
        p->tocando = da_fila;
        imprimir_musica("Tocando agora (da fila): ", p->tocando);
        return 1;
    }
    iterador_proximo(p->posicao);
    return player_tocar(p);
}

int player_anterior(Player *p)
{
    if (p == NULL || lista_vazia(p->playlist)) {
        return 0;
    }
    iterador_anterior(p->posicao);
    return player_tocar(p);
}

int player_enfileirar(Player *p, size_t pos)
{
    if (p == NULL || pos >= lista_tamanho(p->playlist)) {
        return 0;
    }
    Iterador *it = iterador_criar(p->playlist);
    if (it == NULL) {
        return 0;
    }
    for (size_t i = 0; i < pos; i++) {
        iterador_proximo(it);
    }
    int ok = fila_enfileirar(p->fila, iterador_atual(it));
    iterador_destruir(it);
    return ok;
}

/* Tira 'alvo' da fila usando so a API publica: gira a fila uma volta completa. */
static void remover_da_fila(Fila *f, Musica *alvo)
{
    size_t n = fila_tamanho(f);
    for (size_t i = 0; i < n; i++) {
        Musica *m = fila_desenfileirar(f);
        if (m != alvo) {
            fila_enfileirar(f, m); /* cabe: acabamos de liberar uma vaga */
        }
    }
}

int player_remover_atual(Player *p)
{
    if (p == NULL || lista_vazia(p->playlist)) {
        return 0;
    }
    Musica *alvo = iterador_atual(p->posicao);
    remover_da_fila(p->fila, alvo);
    if (p->tocando == alvo) {
        p->tocando = NULL;
    }
    iterador_remover(p->posicao);
    musica_destruir(alvo);
    return 1;
}

void player_listar_playlist(const Player *p)
{
    if (p == NULL || lista_vazia(p->playlist)) {
        printf("(playlist vazia)\n");
        return;
    }
    Iterador *it = iterador_criar(p->playlist);
    if (it == NULL) {
        return;
    }
    Musica *atual = iterador_atual(p->posicao);
    for (size_t i = 0; i < lista_tamanho(p->playlist); i++) {
        Musica *m = iterador_atual(it);
        char prefixo[32];
        snprintf(prefixo, sizeof prefixo, "%s%2zu. ", m == atual ? "> " : "  ", i);
        imprimir_musica(prefixo, m);
        iterador_proximo(it);
    }
    iterador_destruir(it);
}

void player_listar_fila(Player *p)
{
    if (p == NULL || fila_vazia(p->fila)) {
        printf("(fila vazia)\n");
        return;
    }
    size_t n = fila_tamanho(p->fila);
    for (size_t i = 0; i < n; i++) { /* gira a fila imprimindo, preservando a ordem */
        Musica *m = fila_desenfileirar(p->fila);
        char prefixo[32];
        snprintf(prefixo, sizeof prefixo, "  %zu. ", i + 1);
        imprimir_musica(prefixo, m);
        fila_enfileirar(p->fila, m);
    }
}
