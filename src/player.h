/**
 * @file player.h
 * @brief Logica do player de musica (sem leitura de teclado).
 *
 * Usa uma Lista circular como playlist (tocar "infinitamente") e uma Fila como
 * fila de reproducao ("tocar em seguida"). A playlist e dona das musicas.
 */
#ifndef PLAYER_H
#define PLAYER_H

#include "musica.h"

/** Tipo opaco do player. */
typedef struct player Player;

/** @brief Cria um player vazio. @return Player ou NULL se faltar memoria. */
Player *player_criar(void);

/** @brief Libera o player e todas as musicas da playlist. Aceita NULL. */
void player_destruir(Player *p);

/**
 * @brief Adiciona uma musica ao final da playlist. O player assume a posse dela.
 * @return 1 sucesso; 0 em caso de erro (nesse caso a musica NAO e assumida).
 */
int player_adicionar(Player *p, Musica *m);

/**
 * @brief Carrega musicas de um arquivo texto, uma por linha: titulo;artista;segundos
 * @return Quantidade de musicas carregadas, ou -1 se o arquivo nao abrir.
 *         Linhas invalidas sao ignoradas.
 */
int player_carregar_arquivo(Player *p, const char *caminho);

/** @brief Comeca/reinicia a reproducao pela posicao atual da playlist. @return 1 ok; 0 se vazia. */
int player_tocar(Player *p);

/**
 * @brief Passa para a proxima musica: se a fila nao estiver vazia toca a primeira
 *        da fila; senao avanca na playlist (que e circular). @return 1 ok; 0 se nao ha musicas.
 */
int player_proxima(Player *p);

/** @brief Volta uma musica na playlist (circular). @return 1 ok; 0 se vazia. */
int player_anterior(Player *p);

/** @brief Coloca na fila de reproducao a musica da posicao pos (0 = primeira). @return 1 ok; 0 invalido. */
int player_enfileirar(Player *p, size_t pos);

/** @brief Remove da playlist (e da fila) a musica da posicao atual. @return 1 ok; 0 se vazia. */
int player_remover_atual(Player *p);

/** @brief Imprime a playlist numerada, marcando a posicao atual. */
void player_listar_playlist(const Player *p);

/** @brief Imprime a fila de reproducao. */
void player_listar_fila(Player *p);

#endif
