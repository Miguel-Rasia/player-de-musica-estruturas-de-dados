# Player de Música — Estruturas de Dados

Projeto prático em grupo da disciplina de Estruturas de Dados: um player de música
em modo texto que toca a playlist **infinitamente** e possui uma **fila de reprodução**.

## Integrantes

- Fabrizio Augusto — fila.h, fila.c, musica.h e musica.c
- João Vitor — Apresentação do projeto
- Luiz Miguel — Documentação, Doxygen, GitHub e testes automatizados
- Tácio Heleno — lista.h e lista.c

## Estruturas de dados (implementadas pelo grupo)

| Estrutura | Arquivos | Uso na aplicação |
|---|---|---|
| Lista circular, duplamente encadeada, com nó sentinela + Iterador | `src/lista.h/.c` | Playlist. O iterador é a "posição atual"; ao passar da última, volta à primeira. |
| Fila (array dinâmico circular, cresce ao encher) | `src/fila.h/.c` | Fila de reprodução ("tocar em seguida"). |
| TAD Música | `src/musica.h/.c` | Dados de cada música. |

A aplicação (`src/player.c`, `src/main.c`) usa **somente** a API pública (tipos opacos).

### Complexidade

| Operação | Custo |
|---|---|
| `lista_inserir_*`, `lista_remover_*`, `lista_inicio/fim`, `lista_tamanho` | O(1) |
| `iterador_proximo/anterior/inserir_antes/remover` | O(1) |
| `lista_destruir` | O(n) |
| `fila_enfileirar` | O(1) amortizado (O(n) ao crescer) |
| `fila_desenfileirar`, `fila_frente`, `fila_tamanho` | O(1) |

### Gerenciamento de memória

- A **playlist é dona das músicas** (`player_destruir` libera todas).
- `Lista` e `Fila` guardam ponteiros e **não** liberam os itens; só a própria estrutura.
- Falhas de `malloc` são tratadas e devolvidas como erro (`NULL` ou `0`).

## Compilar e executar

```bash
make                            # gera ./player
./player playlist_exemplo.txt   # o arquivo é opcional
```

Formato do arquivo de playlist (uma música por linha): `titulo;artista;segundos`

## Menu

`1` adicionar música
`2` carregar arquivo
`3` listar playlist
`4` tocar
`5` próxima (toca a fila primeiro; se vazia, avança na playlist)
`6` anterior
`7` adicionar à fila
`8` ver fila
`9` remover a música atual
`0` sair

## Testes, memória e documentação
### Linux/Ubuntu

```bash
sudo apt install check valgrind doxygen   # dependências (Debian/Ubuntu)
make test       # testes unitários (Check)
make valgrind   # testes + app sob Valgrind (verifica vazamentos)
make doc        # documentação em docs/html/index.html (Doxygen)
```

### Windows (MSYS2)

1. Instale o [MSYS2](https://www.msys2.org) (instalador padrão).
2. Abra o terminal **MSYS2 UCRT64** pelo menu Iniciar (não use PowerShell nem CMD).
3. Instale as dependências:
   ```bash
   pacman -Syu
   pacman -S make mingw-w64-ucrt-x86_64-gcc mingw-w64-ucrt-x86_64-pkgconf mingw-w64-ucrt-x86_64-check
   ```
   Se o `-Syu` pedir, feche e reabra o terminal e repita o comando.
4. Entre na pasta do projeto (o disco `C:` fica em `/c/`):
   ```bash
   cd /c/Users/SEU_USUARIO/caminho-do-projeto
   ```
5. Compile e execute:
   ```bash
   make
   ./player playlist_exemplo.txt
   ```
6. Rode os testes unitários (no Windows o Check não tem `fork`, por isso `CK_FORK=no`):
   ```bash
   CK_FORK=no make test
   ```

> **Observações:** o Valgrind não existe para Windows, então `make valgrind` deve ser executado em Linux ou WSL.
A documentação (`make doc`) requer o [Doxygen](https://www.doxygen.nl) instalado.
Para executar o comando `make doc` talvez seja necessário indicar ao MSYS2 aonde está o seu Doxygen. Para isso, execute: `export PATH="$PATH:/c/Program Files/doxygen/bin"`.
    

## Estrutura

```
src/     código-fonte (módulos e aplicação)
tests/   testes unitários (Check)
Makefile
Doxyfile
playlist_exemplo.txt
```
