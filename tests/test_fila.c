#include <check.h>
#include "../src/fila.h"

static int v[100];

START_TEST(criada_vazia)
{
    Fila *f = fila_criar();
    ck_assert_ptr_nonnull(f);
    ck_assert_int_eq(fila_vazia(f), 1);
    ck_assert_uint_eq(fila_tamanho(f), 0);
    ck_assert_ptr_null(fila_frente(f));
    ck_assert_ptr_null(fila_desenfileirar(f));
    fila_destruir(f);
}
END_TEST

START_TEST(ordem_fifo)
{
    Fila *f = fila_criar();
    for (int i = 0; i < 3; i++) ck_assert_int_eq(fila_enfileirar(f, &v[i]), 1);
    ck_assert_ptr_eq(fila_frente(f), &v[0]);
    ck_assert_uint_eq(fila_tamanho(f), 3);
    for (int i = 0; i < 3; i++) ck_assert_ptr_eq(fila_desenfileirar(f), &v[i]);
    ck_assert_int_eq(fila_vazia(f), 1);
    fila_destruir(f);
}
END_TEST

START_TEST(cresce_alem_da_capacidade_inicial)
{
    Fila *f = fila_criar();
    for (int i = 0; i < 100; i++) ck_assert_int_eq(fila_enfileirar(f, &v[i]), 1);
    ck_assert_uint_eq(fila_tamanho(f), 100);
    for (int i = 0; i < 100; i++) ck_assert_ptr_eq(fila_desenfileirar(f), &v[i]);
    fila_destruir(f);
}
END_TEST

START_TEST(crescimento_com_fila_enrolada)
{
    /* faz o inicio andar para o meio do array e depois forca o crescimento */
    Fila *f = fila_criar();
    for (int i = 0; i < 6; i++) fila_enfileirar(f, &v[i]);
    for (int i = 0; i < 5; i++) fila_desenfileirar(f);      /* resta v[5] */
    for (int i = 6; i < 20; i++) fila_enfileirar(f, &v[i]); /* enrola e cresce */
    for (int i = 5; i < 20; i++) ck_assert_ptr_eq(fila_desenfileirar(f), &v[i]);
    ck_assert_int_eq(fila_vazia(f), 1);
    fila_destruir(f);
}
END_TEST

START_TEST(parametros_invalidos)
{
    Fila *f = fila_criar();
    ck_assert_int_eq(fila_enfileirar(NULL, &v[0]), 0);
    ck_assert_int_eq(fila_enfileirar(f, NULL), 0);
    ck_assert_uint_eq(fila_tamanho(f), 0);
    ck_assert_int_eq(fila_vazia(NULL), 1);
    ck_assert_uint_eq(fila_tamanho(NULL), 0);
    ck_assert_ptr_null(fila_frente(NULL));
    ck_assert_ptr_null(fila_desenfileirar(NULL));
    fila_destruir(NULL);
    fila_destruir(f);
}
END_TEST

Suite *suite_fila(void)
{
    Suite *s = suite_create("Fila");
    TCase *tc = tcase_create("core");
    tcase_add_test(tc, criada_vazia);
    tcase_add_test(tc, ordem_fifo);
    tcase_add_test(tc, cresce_alem_da_capacidade_inicial);
    tcase_add_test(tc, crescimento_com_fila_enrolada);
    tcase_add_test(tc, parametros_invalidos);
    suite_add_tcase(s, tc);
    return s;
}
