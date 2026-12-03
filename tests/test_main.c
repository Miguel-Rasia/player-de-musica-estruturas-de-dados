#include <check.h>
#include <stdlib.h>

Suite *suite_musica(void);
Suite *suite_fila(void);
Suite *suite_lista(void);

int main(void)
{
    SRunner *sr = srunner_create(suite_musica());
    srunner_add_suite(sr, suite_fila());
    srunner_add_suite(sr, suite_lista());
    srunner_run_all(sr, CK_NORMAL);
    int falhas = srunner_ntests_failed(sr);
    srunner_free(sr);
    return falhas == 0 ? EXIT_SUCCESS : EXIT_FAILURE;
}
