/* Testes da impressão da estrutura do documento. */
#include <stdlib.h>

#include "dominio/estatisticas.h"
#include "saida/impressao.h"
#include "dominio/tag.h"
#include "teste.h"

static char *conteudo_capturado = NULL;
static size_t tamanho_capturado = 0;

static FILE *iniciar_captura(void)
{
    return open_memstream(&conteudo_capturado, &tamanho_capturado);
}

/* Fecha a captura e compara o que foi impresso com o esperado. */
#define VERIFICAR_CAPTURA(esperado, saida)                                    \
    do {                                                                      \
        fclose(saida);                                                        \
        VERIFICAR_TEXTO(esperado, conteudo_capturado);                        \
        free(conteudo_capturado);                                             \
    } while (0)

static void imprime_abertura_sem_atributos(void)
{
    FILE *saida = iniciar_captura();
    Tag *tag = tag_criar("p");

    impressao_abertura(saida, 0, tag);
    VERIFICAR_CAPTURA("<p>\n", saida);
    tag_destruir(tag);
}

static void recua_dois_espacos_por_nivel(void)
{
    FILE *saida = iniciar_captura();
    Tag *tag = tag_criar("p");

    impressao_abertura(saida, 3, tag);
    VERIFICAR_CAPTURA("      <p>\n", saida);
    tag_destruir(tag);
}

static void imprime_atributos_com_e_sem_valor(void)
{
    FILE *saida = iniciar_captura();
    Tag *tag = tag_criar("input");

    tag_adicionar_atributo(tag, "type", "text");
    tag_adicionar_atributo(tag, "disabled", NULL);
    tag_adicionar_atributo(tag, "value", "");
    impressao_abertura(saida, 0, tag);
    VERIFICAR_CAPTURA("<input type=\"text\" disabled value=\"\">\n", saida);
    tag_destruir(tag);
}

static void usa_aspas_simples_quando_o_valor_tem_aspas_duplas(void)
{
    FILE *saida = iniciar_captura();
    Tag *tag = tag_criar("a");

    tag_adicionar_atributo(tag, "title", "diga \"oi\"");
    impressao_abertura(saida, 0, tag);
    VERIFICAR_CAPTURA("<a title='diga \"oi\"'>\n", saida);
    tag_destruir(tag);
}

static void imprime_fechamento_recuado(void)
{
    FILE *saida = iniciar_captura();

    impressao_fechamento(saida, 1, "body");
    VERIFICAR_CAPTURA("  </body>\n", saida);
}

static void imprime_texto_recuado(void)
{
    FILE *saida = iniciar_captura();

    impressao_texto(saida, 2, "Olá, mundo!");
    VERIFICAR_CAPTURA("    Olá, mundo!\n", saida);
}

static void imprime_declaracao_na_raiz(void)
{
    FILE *saida = iniciar_captura();

    impressao_declaracao(saida, "<!DOCTYPE html>");
    VERIFICAR_CAPTURA("<!DOCTYPE html>\n", saida);
}

static void imprime_as_estatisticas_no_formato_do_enunciado(void)
{
    FILE *saida = iniciar_captura();
    Estatisticas estatisticas;

    estatisticas_iniciar(&estatisticas);
    estatisticas_registrar_trecho(&estatisticas, "a\nb\n", 4);
    estatisticas_registrar_par(&estatisticas);
    estatisticas_somar_caracteres(&estatisticas, 1533);
    impressao_estatisticas(saida, &estatisticas);
    VERIFICAR_CAPTURA("Quantidade de pares de tags HTML: 1;\n"
                      "Quantidade de linhas: 2;\n"
                      "Quantidade de caracteres do conteúdo: 1533.\n",
                      saida);
}

int main(void)
{
    EXECUTAR(imprime_abertura_sem_atributos);
    EXECUTAR(recua_dois_espacos_por_nivel);
    EXECUTAR(imprime_atributos_com_e_sem_valor);
    EXECUTAR(usa_aspas_simples_quando_o_valor_tem_aspas_duplas);
    EXECUTAR(imprime_fechamento_recuado);
    EXECUTAR(imprime_texto_recuado);
    EXECUTAR(imprime_declaracao_na_raiz);
    EXECUTAR(imprime_as_estatisticas_no_formato_do_enunciado);
    return RESUMO();
}
