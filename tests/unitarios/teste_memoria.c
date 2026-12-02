/* Testes dos utilitários de memória. */
#include <stdlib.h>

#include "util/memoria.h"
#include "teste.h"

static void aloca_um_bloco_utilizavel(void)
{
    int *numeros = memoria_alocar(3 * sizeof *numeros);

    VERIFICAR(numeros != NULL);
    numeros[2] = 7;
    VERIFICAR_INT(7, numeros[2]);
    free(numeros);
}

static void realoca_preservando_o_conteudo(void)
{
    char *texto = memoria_alocar(2);

    texto[0] = 'a';
    texto = memoria_realocar(texto, 64);
    VERIFICAR_INT('a', texto[0]);
    free(texto);
}

static void duplica_apenas_o_trecho_pedido(void)
{
    char *copia = memoria_duplicar_texto("abcdef", 3);

    VERIFICAR_TEXTO("abc", copia);
    free(copia);
}

static void duplica_trecho_vazio(void)
{
    char *copia = memoria_duplicar_texto("abc", 0);

    VERIFICAR_TEXTO("", copia);
    free(copia);
}

int main(void)
{
    EXECUTAR(aloca_um_bloco_utilizavel);
    EXECUTAR(realoca_preservando_o_conteudo);
    EXECUTAR(duplica_apenas_o_trecho_pedido);
    EXECUTAR(duplica_trecho_vazio);
    return RESUMO();
}
