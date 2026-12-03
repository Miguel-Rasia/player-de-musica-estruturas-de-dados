/**
 * @file main.c
 * @brief Interface de texto do player de musica (menu e leitura de dados).
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "player.h"

/* Le uma linha sem o '\n'. Retorna 0 em EOF. */
static int ler_linha(const char *pergunta, char *buf, size_t tam)
{
    printf("%s", pergunta);
    if (fgets(buf, (int)tam, stdin) == NULL) {
        return 0;
    }
    buf[strcspn(buf, "\r\n")] = '\0';
    return 1;
}

/* Le um inteiro nao negativo; retorna -1 se a entrada for invalida. */
static long ler_numero(const char *pergunta)
{
    char buf[64], *fim;
    if (!ler_linha(pergunta, buf, sizeof buf)) {
        return -1;
    }
    long n = strtol(buf, &fim, 10);
    if (fim == buf || *fim != '\0' || n < 0) {
        return -1;
    }
    return n;
}

static void adicionar_manual(Player *p)
{
    char titulo[100], artista[100];
    if (!ler_linha("Titulo: ", titulo, sizeof titulo) ||
        !ler_linha("Artista: ", artista, sizeof artista)) {
        return;
    }
    long dur = ler_numero("Duracao em segundos: ");
    Musica *m = musica_criar(titulo, artista, (int)dur);
    if (m == NULL || dur > 86400) {
        printf("Dados invalidos (titulo/artista vazios ou duracao invalida).\n");
        musica_destruir(m);
    } else if (!player_adicionar(p, m)) {
        printf("Falha ao adicionar (memoria).\n");
        musica_destruir(m);
    } else {
        printf("Musica adicionada.\n");
    }
}

static void menu(void)
{
    printf("\n=== PLAYER ===\n"
           "1 Adicionar musica      2 Carregar de arquivo\n"
           "3 Listar playlist       4 Tocar\n"
           "5 Proxima               6 Anterior\n"
           "7 Adicionar a fila      8 Ver fila\n"
           "9 Remover atual         0 Sair\n");
}

int main(int argc, char **argv)
{
    Player *p = player_criar();
    if (p == NULL) {
        fprintf(stderr, "Erro: sem memoria.\n");
        return 1;
    }
    if (argc > 1) {
        int n = player_carregar_arquivo(p, argv[1]);
        if (n < 0) {
            fprintf(stderr, "Aviso: nao foi possivel abrir '%s'.\n", argv[1]);
        } else {
            printf("%d musica(s) carregada(s) de '%s'.\n", n, argv[1]);
        }
    }

    long op;
    do {
        menu();
        op = ler_numero("Opcao: ");
        switch (op) {
        case 1: adicionar_manual(p); break;
        case 2: {
            char caminho[256];
            if (ler_linha("Arquivo: ", caminho, sizeof caminho)) {
                int n = player_carregar_arquivo(p, caminho);
                if (n < 0) printf("Nao foi possivel abrir o arquivo.\n");
                else printf("%d musica(s) carregada(s).\n", n);
            }
            break;
        }
        case 3: player_listar_playlist(p); break;
        case 4: if (!player_tocar(p)) printf("Playlist vazia.\n"); break;
        case 5: if (!player_proxima(p)) printf("Playlist vazia.\n"); break;
        case 6: if (!player_anterior(p)) printf("Playlist vazia.\n"); break;
        case 7: {
            player_listar_playlist(p);
            long pos = ler_numero("Numero da musica a enfileirar: ");
            if (pos < 0 || !player_enfileirar(p, (size_t)pos)) printf("Posicao invalida.\n");
            else printf("Adicionada a fila.\n");
            break;
        }
        case 8: player_listar_fila(p); break;
        case 9: if (!player_remover_atual(p)) printf("Playlist vazia.\n");
                else printf("Musica atual removida.\n");
                break;
        case 0: break;
        default: if (op != -1 || !feof(stdin)) printf("Opcao invalida.\n"); else op = 0;
        }
    } while (op != 0);

    player_destruir(p);
    return 0;
}
