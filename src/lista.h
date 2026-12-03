/**
 * @file lista.h
 * @brief TAD Lista circular, duplamente encadeada, com no sentinela, e seu Iterador.
 *
 * A lista guarda ponteiros (void *) e NAO e dona dos itens: quem insere continua
 * responsavel por liberar cada item (use o valor retornado pelas remocoes).
 * Itens NULL sao rejeitados, assim NULL pode indicar "lista vazia" nos retornos.
 *
 * O Iterador e circular: depois do ultimo elemento, iterador_proximo() volta ao
 * primeiro (e iterador_anterior() faz o caminho inverso). Insercoes/remocoes em
 * posicoes intermediarias sao feitas exclusivamente pelo iterador.
 *
 * ATENCAO: remover um elemento diretamente pela lista (lista_remover_*) invalida
 * qualquer iterador que estivesse apontando para ele. Para remover o elemento
 * apontado por um iterador, use iterador_remover().
 */
#ifndef LISTA_H
#define LISTA_H

#include <stddef.h>

/** Tipo opaco da lista. */
typedef struct lista Lista;
/** Tipo opaco do iterador. */
typedef struct iterador Iterador;

/* ------------------------------ Lista ------------------------------ */

/** @brief Cria uma lista vazia. @return Nova lista ou NULL se faltar memoria. */
Lista *lista_criar(void);

/** @brief Libera a lista e seus nos (nao libera os itens). Aceita NULL. O(n). */
void lista_destruir(Lista *l);

/** @brief 1 se a lista estiver vazia (ou for NULL), 0 caso contrario. O(1). */
int lista_vazia(const Lista *l);

/** @brief Quantidade de elementos (0 se l for NULL). O(1). */
size_t lista_tamanho(const Lista *l);

/** @brief Insere item no inicio. @return 1 sucesso; 0 se l/item NULL ou sem memoria. O(1). */
int lista_inserir_inicio(Lista *l, void *item);

/** @brief Insere item no fim. @return 1 sucesso; 0 se l/item NULL ou sem memoria. O(1). */
int lista_inserir_fim(Lista *l, void *item);

/** @brief Remove o primeiro elemento. @return O item removido, ou NULL se vazia. O(1). */
void *lista_remover_inicio(Lista *l);

/** @brief Remove o ultimo elemento. @return O item removido, ou NULL se vazia. O(1). */
void *lista_remover_fim(Lista *l);

/** @brief Primeiro item sem remove-lo, ou NULL se vazia. O(1). */
void *lista_inicio(const Lista *l);

/** @brief Ultimo item sem remove-lo, ou NULL se vazia. O(1). */
void *lista_fim(const Lista *l);

/* ----------------------------- Iterador ---------------------------- */

/**
 * @brief Cria um iterador apontando para o primeiro elemento.
 *
 * Se a lista estiver vazia o iterador fica "sem posicao" (iterador_atual() = NULL);
 * depois que a lista receber elementos, iterador_proximo() o leva ao primeiro.
 * @return Novo iterador, ou NULL se l for NULL ou faltar memoria.
 */
Iterador *iterador_criar(Lista *l);

/** @brief Libera o iterador (nao altera a lista). Aceita NULL. */
void iterador_destruir(Iterador *it);

/** @brief Item apontado pelo iterador, ou NULL se nao houver posicao. O(1). */
void *iterador_atual(const Iterador *it);

/** @brief Avanca (circular). @return 1 se moveu; 0 se it NULL ou lista vazia. O(1). */
int iterador_proximo(Iterador *it);

/** @brief Retrocede (circular). @return 1 se moveu; 0 se it NULL ou lista vazia. O(1). */
int iterador_anterior(Iterador *it);

/**
 * @brief Insere item imediatamente antes da posicao atual (a posicao nao muda).
 *        Se a lista estiver vazia, o item vira o unico elemento e o iterador aponta para ele.
 * @return 1 sucesso; 0 se it/item NULL ou sem memoria. O(1).
 */
int iterador_inserir_antes(Iterador *it, void *item);

/**
 * @brief Remove o elemento apontado; o iterador passa a apontar para o proximo
 *        (circular). Se a lista ficar vazia, o iterador fica "sem posicao".
 * @return O item removido, ou NULL se nao houver elemento apontado. O(1).
 */
void *iterador_remover(Iterador *it);

#endif
