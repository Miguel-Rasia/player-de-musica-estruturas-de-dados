/**
 * @file fila.h
 * @brief TAD Fila (FIFO) generica, com array dinamico circular que cresce sozinho.
 *
 * A fila guarda ponteiros (void *) e NAO e dona dos itens: quem insere continua
 * responsavel por liberar cada item. fila_destruir() libera apenas a fila.
 * Itens NULL sao rejeitados, assim NULL pode indicar "fila vazia" nos retornos.
 */
#ifndef FILA_H
#define FILA_H

#include <stddef.h>

/** Tipo opaco da fila. */
typedef struct fila Fila;

/**
 * @brief Cria uma fila vazia.
 * @return Nova fila, ou NULL se faltar memoria.
 */
Fila *fila_criar(void);

/**
 * @brief Insere um item no final da fila. Se estiver cheia, a capacidade dobra.
 * @param f    Fila.
 * @param item Item a inserir (nao pode ser NULL).
 * @return 1 em caso de sucesso; 0 se f ou item for NULL ou se faltar memoria
 *         (nesse caso a fila permanece inalterada).
 * @note Complexidade: O(1) amortizado (O(n) no instante do crescimento).
 */
int fila_enfileirar(Fila *f, void *item);

/**
 * @brief Remove e retorna o item do inicio da fila.
 * @return O item removido, ou NULL se a fila for NULL ou estiver vazia. O(1).
 */
void *fila_desenfileirar(Fila *f);

/**
 * @brief Retorna o item do inicio sem remove-lo.
 * @return O item, ou NULL se a fila for NULL ou estiver vazia. O(1).
 */
void *fila_frente(const Fila *f);

/** @brief 1 se a fila estiver vazia (ou for NULL), 0 caso contrario. O(1). */
int fila_vazia(const Fila *f);

/** @brief Quantidade de itens na fila (0 se f for NULL). O(1). */
size_t fila_tamanho(const Fila *f);

/** @brief Libera a fila (nao libera os itens). Aceita NULL. */
void fila_destruir(Fila *f);

#endif
