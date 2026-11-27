/*
 * Analisador de código HTML: ponto de entrada do programa.
 *
 * Uso: analisador [arquivo.html]
 * Sem argumentos, o documento é lido da entrada padrão.
 */
#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "analisador.h"

int main(int argc, char *argv[])
{
    FILE *entrada = stdin;

    if (argc > 2) {
        fprintf(stderr, "Uso: %s [arquivo.html]\n", argv[0]);
        return EXIT_FAILURE;
    }
    if (argc == 2) {
        entrada = fopen(argv[1], "r");
        if (entrada == NULL) {
            fprintf(stderr, "%s: não foi possível abrir '%s': %s\n",
                    argv[0], argv[1], strerror(errno));
            return EXIT_FAILURE;
        }
    }

    analisador_processar(entrada, stdout);

    if (entrada != stdin) {
        fclose(entrada);
    }
    return EXIT_SUCCESS;
}
