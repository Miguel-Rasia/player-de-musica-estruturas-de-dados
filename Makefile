CC      = gcc
CFLAGS  = -Wall -Wextra -pedantic -std=c11 -g
SRC     = src/musica.c src/fila.c src/lista.c
APP     = src/player.c src/main.c

all: player

player: $(SRC) $(APP) $(wildcard src/*.h)
	$(CC) $(CFLAGS) -o $@ $(SRC) $(APP)

# Testes unitarios (requer a biblioteca Check: sudo apt install check)
test_runner: $(SRC) tests/test_main.c tests/test_musica.c tests/test_fila.c tests/test_lista.c
	$(CC) $(CFLAGS) -o $@ $(SRC) tests/test_main.c tests/test_musica.c \
	    tests/test_fila.c tests/test_lista.c $(shell pkg-config --cflags --libs check)

test: test_runner
	./test_runner

# Verifica vazamentos de memoria (requer valgrind)
valgrind: test_runner player
	CK_FORK=no valgrind --leak-check=full --error-exitcode=1 ./test_runner
	printf '3\n4\n5\n7\n2\n8\n9\n3\n0\n' | valgrind --leak-check=full --error-exitcode=1 ./player playlist_exemplo.txt

# Documentacao HTML em docs/html (requer doxygen)
doc:
	doxygen Doxyfile

clean:
	rm -rf player test_runner docs

.PHONY: all test valgrind doc clean
