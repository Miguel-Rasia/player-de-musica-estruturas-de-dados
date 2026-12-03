/**
 * @file musica.h
 * @brief TAD Musica: representa uma musica (titulo, artista e duracao).
 *
 * O tipo e opaco: a aplicacao so acessa os dados pelas funcoes abaixo.
 * Este modulo NAO faz leitura nem impressao; isso e papel da aplicacao.
 */
#ifndef MUSICA_H
#define MUSICA_H

/** Tipo opaco que representa uma musica. */
typedef struct musica Musica;

/**
 * @brief Cria uma musica copiando os dados recebidos.
 * @param titulo   Titulo (nao vazio). Truncado se passar de 99 caracteres.
 * @param artista  Artista (nao vazio). Truncado se passar de 99 caracteres.
 * @param duracao_segundos Duracao em segundos (> 0).
 * @return Nova musica, ou NULL se algum parametro for invalido ou faltar memoria.
 * @note Complexidade: O(1). Quem cria deve liberar com musica_destruir().
 */
Musica *musica_criar(const char *titulo, const char *artista, int duracao_segundos);

/** @brief Titulo da musica (string interna; nao modificar nem liberar). NULL se m for NULL. */
const char *musica_titulo(const Musica *m);

/** @brief Artista da musica (string interna; nao modificar nem liberar). NULL se m for NULL. */
const char *musica_artista(const Musica *m);

/** @brief Duracao em segundos, ou -1 se m for NULL. */
int musica_duracao(const Musica *m);

/** @brief Libera a musica. Aceita NULL. */
void musica_destruir(Musica *m);

#endif
