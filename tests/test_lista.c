#include <check.h>
#include "../src/lista.h"

static int v[10];

START_TEST(criada_vazia)
{
    Lista *l = lista_criar();
    ck_assert_ptr_nonnull(l);
    ck_assert_int_eq(lista_vazia(l), 1);
    ck_assert_uint_eq(lista_tamanho(l), 0);
    ck_assert_ptr_null(lista_inicio(l));
    ck_assert_ptr_null(lista_fim(l));
    ck_assert_ptr_null(lista_remover_inicio(l));
    ck_assert_ptr_null(lista_remover_fim(l));
    lista_destruir(l);
}
END_TEST

START_TEST(extremidades)
{
    Lista *l = lista_criar();
    ck_assert_int_eq(lista_inserir_fim(l, &v[1]), 1);
    ck_assert_int_eq(lista_inserir_fim(l, &v[2]), 1);
    ck_assert_int_eq(lista_inserir_inicio(l, &v[0]), 1); /* v0 v1 v2 */
    ck_assert_uint_eq(lista_tamanho(l), 3);
    ck_assert_ptr_eq(lista_inicio(l), &v[0]);
    ck_assert_ptr_eq(lista_fim(l), &v[2]);
    ck_assert_ptr_eq(lista_remover_inicio(l), &v[0]);
    ck_assert_ptr_eq(lista_remover_fim(l), &v[2]);
    ck_assert_ptr_eq(lista_remover_inicio(l), &v[1]);
    ck_assert_int_eq(lista_vazia(l), 1);
    lista_destruir(l);
}
END_TEST

START_TEST(parametros_invalidos)
{
    Lista *l = lista_criar();
    ck_assert_int_eq(lista_inserir_fim(NULL, &v[0]), 0);
    ck_assert_int_eq(lista_inserir_inicio(l, NULL), 0);
    ck_assert_int_eq(lista_inserir_fim(l, NULL), 0);
    ck_assert_int_eq(lista_vazia(NULL), 1);
    ck_assert_uint_eq(lista_tamanho(NULL), 0);
    ck_assert_ptr_null(lista_remover_inicio(NULL));
    ck_assert_ptr_null(lista_inicio(NULL));
    ck_assert_ptr_null(iterador_criar(NULL));
    ck_assert_ptr_null(iterador_atual(NULL));
    ck_assert_int_eq(iterador_proximo(NULL), 0);
    ck_assert_ptr_null(iterador_remover(NULL));
    lista_destruir(NULL);
    iterador_destruir(NULL);
    lista_destruir(l);
}
END_TEST

START_TEST(iterador_e_circular)
{
    Lista *l = lista_criar();
    for (int i = 0; i < 3; i++) lista_inserir_fim(l, &v[i]);
    Iterador *it = iterador_criar(l);
    ck_assert_ptr_eq(iterador_atual(it), &v[0]);
    for (int volta = 0; volta < 2; volta++)          /* da 2 voltas completas */
        for (int i = 0; i < 3; i++) {
            ck_assert_ptr_eq(iterador_atual(it), &v[i]);
            ck_assert_int_eq(iterador_proximo(it), 1);
        }
    ck_assert_int_eq(iterador_anterior(it), 1);      /* de v0 volta para v2 */
    ck_assert_ptr_eq(iterador_atual(it), &v[2]);
    iterador_destruir(it);
    lista_destruir(l);
}
END_TEST

START_TEST(iterador_lista_unitaria_e_vazia)
{
    Lista *l = lista_criar();
    Iterador *it = iterador_criar(l);
    ck_assert_ptr_null(iterador_atual(it));
    ck_assert_int_eq(iterador_proximo(it), 0);
    ck_assert_int_eq(iterador_anterior(it), 0);
    lista_inserir_fim(l, &v[0]);
    ck_assert_int_eq(iterador_proximo(it), 1);       /* posiciona no primeiro */
    ck_assert_ptr_eq(iterador_atual(it), &v[0]);
    iterador_proximo(it);                            /* unitaria: fica no mesmo */
    ck_assert_ptr_eq(iterador_atual(it), &v[0]);
    iterador_anterior(it);
    ck_assert_ptr_eq(iterador_atual(it), &v[0]);
    iterador_destruir(it);
    lista_destruir(l);
}
END_TEST

START_TEST(iterador_inserir_no_meio)
{
    Lista *l = lista_criar();
    lista_inserir_fim(l, &v[0]);
    lista_inserir_fim(l, &v[2]);
    Iterador *it = iterador_criar(l);
    iterador_proximo(it);                            /* em v2 */
    ck_assert_int_eq(iterador_inserir_antes(it, &v[1]), 1);
    ck_assert_ptr_eq(iterador_atual(it), &v[2]);     /* posicao nao muda */
    ck_assert_uint_eq(lista_tamanho(l), 3);
    iterador_anterior(it);
    ck_assert_ptr_eq(iterador_atual(it), &v[1]);
    iterador_anterior(it);
    ck_assert_ptr_eq(iterador_atual(it), &v[0]);
    ck_assert_int_eq(iterador_inserir_antes(it, NULL), 0);
    iterador_destruir(it);
    lista_destruir(l);
}
END_TEST

START_TEST(iterador_inserir_em_lista_vazia)
{
    Lista *l = lista_criar();
    Iterador *it = iterador_criar(l);
    ck_assert_int_eq(iterador_inserir_antes(it, &v[0]), 1);
    ck_assert_ptr_eq(iterador_atual(it), &v[0]);
    ck_assert_uint_eq(lista_tamanho(l), 1);
    iterador_destruir(it);
    lista_destruir(l);
}
END_TEST

START_TEST(iterador_remover_casos)
{
    Lista *l = lista_criar();
    for (int i = 0; i < 3; i++) lista_inserir_fim(l, &v[i]);
    Iterador *it = iterador_criar(l);
    iterador_proximo(it);                            /* em v1 (meio) */
    ck_assert_ptr_eq(iterador_remover(it), &v[1]);
    ck_assert_ptr_eq(iterador_atual(it), &v[2]);     /* vai para o proximo */
    ck_assert_ptr_eq(iterador_remover(it), &v[2]);   /* era o ultimo */
    ck_assert_ptr_eq(iterador_atual(it), &v[0]);     /* da a volta ao primeiro */
    ck_assert_ptr_eq(iterador_remover(it), &v[0]);   /* esvazia */
    ck_assert_ptr_null(iterador_atual(it));
    ck_assert_ptr_null(iterador_remover(it));
    ck_assert_int_eq(lista_vazia(l), 1);
    iterador_destruir(it);
    lista_destruir(l);
}
END_TEST

Suite *suite_lista(void)
{
    Suite *s = suite_create("Lista");
    TCase *tc = tcase_create("core");
    tcase_add_test(tc, criada_vazia);
    tcase_add_test(tc, extremidades);
    tcase_add_test(tc, parametros_invalidos);
    tcase_add_test(tc, iterador_e_circular);
    tcase_add_test(tc, iterador_lista_unitaria_e_vazia);
    tcase_add_test(tc, iterador_inserir_no_meio);
    tcase_add_test(tc, iterador_inserir_em_lista_vazia);
    tcase_add_test(tc, iterador_remover_casos);
    suite_add_tcase(s, tc);
    return s;
}
