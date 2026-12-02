/* Testes da montagem da hierarquia e das estatísticas do documento. */
#include <stdlib.h>

#include "analise/documento.h"
#include "teste.h"

static char *conteudo_capturado = NULL;
static size_t tamanho_capturado = 0;

static Documento *criar_documento(FILE **saida)
{
    *saida = open_memstream(&conteudo_capturado, &tamanho_capturado);
    return documento_criar(*saida);
}

static void abrir(Documento *documento, const char *nome)
{
    Tag *tag = tag_criar(nome);

    documento_abrir_tag(documento, tag, false);
    tag_destruir(tag);
}

static void abrir_autofechada(Documento *documento, const char *nome)
{
    Tag *tag = tag_criar(nome);

    documento_abrir_tag(documento, tag, true);
    tag_destruir(tag);
}

static void texto(Documento *documento, const char *conteudo)
{
    documento_adicionar_texto(documento, conteudo, strlen(conteudo));
}

#define VERIFICAR_ESTRUTURA(esperado, saida)                                  \
    do {                                                                      \
        fflush(saida);                                                        \
        VERIFICAR_TEXTO(esperado, conteudo_capturado);                        \
    } while (0)

static void encerrar(Documento *documento, FILE *saida)
{
    documento_destruir(documento);
    fclose(saida);
    free(conteudo_capturado);
}

static void recua_cada_nivel_da_hierarquia(void)
{
    FILE *saida;
    Documento *documento = criar_documento(&saida);

    abrir(documento, "html");
    abrir(documento, "body");
    abrir(documento, "p");
    texto(documento, "Olá");
    documento_fechar_tag(documento, "p");
    documento_fechar_tag(documento, "body");
    documento_fechar_tag(documento, "html");

    VERIFICAR_ESTRUTURA("<html>\n"
                        "  <body>\n"
                        "    <p>\n"
                        "      Olá\n"
                        "    </p>\n"
                        "  </body>\n"
                        "</html>\n",
                        saida);
    VERIFICAR_INT(3, estatisticas_pares(documento_estatisticas(documento)));
    VERIFICAR_INT(3,
                  estatisticas_caracteres(documento_estatisticas(documento)));
    encerrar(documento, saida);
}

static void imprime_atributos_na_abertura(void)
{
    FILE *saida;
    Documento *documento = criar_documento(&saida);
    Tag *tag = tag_criar("a");

    tag_adicionar_atributo(tag, "href", "x.html");
    documento_abrir_tag(documento, tag, false);
    tag_destruir(tag);

    VERIFICAR_ESTRUTURA("<a href=\"x.html\">\n", saida);
    encerrar(documento, saida);
}

static void br_e_img_contam_como_par_e_nao_aninham(void)
{
    FILE *saida;
    Documento *documento = criar_documento(&saida);

    abrir(documento, "p");
    abrir(documento, "br");
    abrir_autofechada(documento, "img");
    texto(documento, "fim");
    documento_fechar_tag(documento, "p");

    VERIFICAR_ESTRUTURA("<p>\n  <br>\n  <img>\n  fim\n</p>\n", saida);
    VERIFICAR_INT(3, estatisticas_pares(documento_estatisticas(documento)));
    encerrar(documento, saida);
}

static void outras_tags_vazias_nao_contam_nem_aninham(void)
{
    FILE *saida;
    Documento *documento = criar_documento(&saida);

    abrir(documento, "head");
    abrir(documento, "meta");
    abrir(documento, "link");
    documento_fechar_tag(documento, "head");

    VERIFICAR_ESTRUTURA("<head>\n  <meta>\n  <link>\n</head>\n", saida);
    VERIFICAR_INT(1, estatisticas_pares(documento_estatisticas(documento)));
    encerrar(documento, saida);
}

static void tag_autofechada_nao_aninha(void)
{
    FILE *saida;
    Documento *documento = criar_documento(&saida);

    abrir(documento, "svg");
    abrir_autofechada(documento, "path");
    abrir_autofechada(documento, "path");
    documento_fechar_tag(documento, "svg");

    VERIFICAR_ESTRUTURA("<svg>\n  <path>\n  <path>\n</svg>\n", saida);
    VERIFICAR_INT(1, estatisticas_pares(documento_estatisticas(documento)));
    encerrar(documento, saida);
}

static void ignora_fechamento_sem_abertura(void)
{
    FILE *saida;
    Documento *documento = criar_documento(&saida);

    abrir(documento, "p");
    documento_fechar_tag(documento, "div");
    documento_fechar_tag(documento, "p");

    VERIFICAR_ESTRUTURA("<p>\n</p>\n", saida);
    VERIFICAR_INT(1, estatisticas_pares(documento_estatisticas(documento)));
    encerrar(documento, saida);
}

/* <ul><li>um<li>dois</ul>: os <li> não têm fechamento, logo não formam par. */
static void fecha_implicitamente_as_tags_internas(void)
{
    FILE *saida;
    Documento *documento = criar_documento(&saida);

    abrir(documento, "ul");
    abrir(documento, "li");
    texto(documento, "um");
    documento_fechar_tag(documento, "ul");
    abrir(documento, "p");

    VERIFICAR_ESTRUTURA("<ul>\n  <li>\n    um\n</ul>\n<p>\n", saida);
    VERIFICAR_INT(1, estatisticas_pares(documento_estatisticas(documento)));
    encerrar(documento, saida);
}

static void fecha_a_ocorrencia_mais_interna_de_tags_repetidas(void)
{
    FILE *saida;
    Documento *documento = criar_documento(&saida);

    abrir(documento, "div");
    abrir(documento, "div");
    documento_fechar_tag(documento, "div");
    documento_fechar_tag(documento, "div");

    VERIFICAR_ESTRUTURA("<div>\n  <div>\n  </div>\n</div>\n", saida);
    VERIFICAR_INT(2, estatisticas_pares(documento_estatisticas(documento)));
    encerrar(documento, saida);
}

static void nao_exibe_texto_so_de_espacos(void)
{
    FILE *saida;
    Documento *documento = criar_documento(&saida);

    abrir(documento, "p");
    texto(documento, "\n    ");
    documento_fechar_tag(documento, "p");

    VERIFICAR_ESTRUTURA("<p>\n</p>\n", saida);
    VERIFICAR_INT(0,
                  estatisticas_caracteres(documento_estatisticas(documento)));
    encerrar(documento, saida);
}

/* <p>Olá <b>mundo</b>!</p> é exibido como "Olá mundo!": 10 caracteres. */
static void conta_o_espaco_em_torno_de_tags_em_linha(void)
{
    FILE *saida;
    Documento *documento = criar_documento(&saida);

    abrir(documento, "p");
    texto(documento, "Olá ");
    abrir(documento, "b");
    texto(documento, "mundo");
    documento_fechar_tag(documento, "b");
    texto(documento, "!");
    documento_fechar_tag(documento, "p");

    VERIFICAR_ESTRUTURA("<p>\n  Olá\n  <b>\n    mundo\n  </b>\n  !\n</p>\n",
                        saida);
    VERIFICAR_INT(10,
                  estatisticas_caracteres(documento_estatisticas(documento)));
    encerrar(documento, saida);
}

static void nao_conta_espacos_entre_blocos(void)
{
    FILE *saida;
    Documento *documento = criar_documento(&saida);

    abrir(documento, "div");
    texto(documento, "\n  a\n  ");
    abrir(documento, "p");
    texto(documento, " b ");
    documento_fechar_tag(documento, "p");
    texto(documento, "\n  c\n");
    documento_fechar_tag(documento, "div");

    VERIFICAR_INT(3,
                  estatisticas_caracteres(documento_estatisticas(documento)));
    encerrar(documento, saida);
}

static void quebra_de_linha_br_separa_blocos(void)
{
    FILE *saida;
    Documento *documento = criar_documento(&saida);

    abrir(documento, "p");
    texto(documento, "a ");
    abrir(documento, "br");
    texto(documento, " b");
    documento_fechar_tag(documento, "p");

    VERIFICAR_INT(2,
                  estatisticas_caracteres(documento_estatisticas(documento)));
    encerrar(documento, saida);
}

static void conta_as_linhas_do_codigo_fonte(void)
{
    FILE *saida;
    Documento *documento = criar_documento(&saida);

    documento_registrar_fonte(documento, "<p>\n", 4);
    documento_registrar_fonte(documento, "oi\n</p>", 7);

    VERIFICAR_INT(3, estatisticas_linhas(documento_estatisticas(documento)));
    encerrar(documento, saida);
}

static void exibe_a_declaracao_normalizada(void)
{
    FILE *saida;
    Documento *documento = criar_documento(&saida);
    const char *declaracao = "<!DOCTYPE\n   html>";

    documento_declarar(documento, declaracao, strlen(declaracao));
    abrir(documento, "html");

    VERIFICAR_ESTRUTURA("<!DOCTYPE html>\n<html>\n", saida);
    encerrar(documento, saida);
}

int main(void)
{
    EXECUTAR(recua_cada_nivel_da_hierarquia);
    EXECUTAR(imprime_atributos_na_abertura);
    EXECUTAR(br_e_img_contam_como_par_e_nao_aninham);
    EXECUTAR(outras_tags_vazias_nao_contam_nem_aninham);
    EXECUTAR(tag_autofechada_nao_aninha);
    EXECUTAR(ignora_fechamento_sem_abertura);
    EXECUTAR(fecha_implicitamente_as_tags_internas);
    EXECUTAR(fecha_a_ocorrencia_mais_interna_de_tags_repetidas);
    EXECUTAR(nao_exibe_texto_so_de_espacos);
    EXECUTAR(conta_o_espaco_em_torno_de_tags_em_linha);
    EXECUTAR(nao_conta_espacos_entre_blocos);
    EXECUTAR(quebra_de_linha_br_separa_blocos);
    EXECUTAR(conta_as_linhas_do_codigo_fonte);
    EXECUTAR(exibe_a_declaracao_normalizada);
    return RESUMO();
}
