/*
 * Analisador de código HTML: ponto de entrada do programa.
 *
 * Uso: analisador [arquivo.html]
 * Sem argumentos, o documento é lido da entrada padrão.
 *
 * Depois de ler todo o documento, exibe a sua estrutura hierárquica em
 * forma de árvore e as estatísticas: pares de tags, linhas e caracteres do
 * conteúdo.
 */
#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "lexico/analisador.h"
#include "analise/documento.h"
#include "saida/impressao.h"

int main(int argc, char *argv[])
{
    FILE *entrada = stdin;
    Documento *documento;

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

    documento = documento_criar();
    analisador_processar(entrada, documento);

    puts("Estrutura hierárquica do documento:\n");
    impressao_arvore(stdout, documento_arvore(documento));
    putchar('\n');
    impressao_estatisticas(stdout, documento_estatisticas(documento));
    documento_destruir(documento);

    if (entrada != stdin) {
        fclose(entrada);
    }
    return EXIT_SUCCESS;
}
