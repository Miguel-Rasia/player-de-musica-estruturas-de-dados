#include <check.h>
#include <string.h>
#include "../src/musica.h"

START_TEST(criar_valida)
{
    Musica *m = musica_criar("Imagine", "John Lennon", 183);
    ck_assert_ptr_nonnull(m);
    ck_assert_str_eq(musica_titulo(m), "Imagine");
    ck_assert_str_eq(musica_artista(m), "John Lennon");
    ck_assert_int_eq(musica_duracao(m), 183);
    musica_destruir(m);
}
END_TEST

START_TEST(criar_invalida)
{
    ck_assert_ptr_null(musica_criar(NULL, "a", 10));
    ck_assert_ptr_null(musica_criar("t", NULL, 10));
    ck_assert_ptr_null(musica_criar("", "a", 10));
    ck_assert_ptr_null(musica_criar("t", "", 10));
    ck_assert_ptr_null(musica_criar("t", "a", 0));
    ck_assert_ptr_null(musica_criar("t", "a", -5));
}
END_TEST

START_TEST(titulo_longo_e_truncado)
{
    char longo[300];
    memset(longo, 'x', sizeof longo - 1);
    longo[sizeof longo - 1] = '\0';
    Musica *m = musica_criar(longo, "a", 1);
    ck_assert_ptr_nonnull(m);
    ck_assert_uint_eq(strlen(musica_titulo(m)), 99);
    musica_destruir(m);
}
END_TEST

START_TEST(null_seguro)
{
    ck_assert_ptr_null(musica_titulo(NULL));
    ck_assert_ptr_null(musica_artista(NULL));
    ck_assert_int_eq(musica_duracao(NULL), -1);
    musica_destruir(NULL);
}
END_TEST

Suite *suite_musica(void)
{
    Suite *s = suite_create("Musica");
    TCase *tc = tcase_create("core");
    tcase_add_test(tc, criar_valida);
    tcase_add_test(tc, criar_invalida);
    tcase_add_test(tc, titulo_longo_e_truncado);
    tcase_add_test(tc, null_seguro);
    suite_add_tcase(s, tc);
    return s;
}
