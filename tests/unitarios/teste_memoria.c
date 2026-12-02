/* Testes dos utilitários de memória. */
#include <stdlib.h>

#include "util/memoria.h"
#include "unity.h"

void setUp(void)
{
}

void tearDown(void)
{
}

static void aloca_um_bloco_utilizavel(void)
{
    int *numeros = memoria_alocar(3 * sizeof *numeros);

    TEST_ASSERT_NOT_NULL(numeros);
    numeros[2] = 7;
    TEST_ASSERT_EQUAL_INT(7, numeros[2]);
    free(numeros);
}

static void realoca_preservando_o_conteudo(void)
{
    char *texto = memoria_alocar(2);

    texto[0] = 'a';
    texto = memoria_realocar(texto, 64);
    TEST_ASSERT_EQUAL_CHAR('a', texto[0]);
    free(texto);
}

static void duplica_apenas_o_trecho_pedido(void)
{
    char *copia = memoria_duplicar_texto("abcdef", 3);

    TEST_ASSERT_EQUAL_STRING("abc", copia);
    free(copia);
}

static void duplica_trecho_vazio(void)
{
    char *copia = memoria_duplicar_texto("abc", 0);

    TEST_ASSERT_EQUAL_STRING("", copia);
    free(copia);
}

int main(void)
{
    UNITY_BEGIN();
    RUN_TEST(aloca_um_bloco_utilizavel);
    RUN_TEST(realoca_preservando_o_conteudo);
    RUN_TEST(duplica_apenas_o_trecho_pedido);
    RUN_TEST(duplica_trecho_vazio);
    return UNITY_END();
}
