/* Testes da representação de tags e atributos. */
#include <stdlib.h>

#include "dominio/tag.h"
#include "teste.h"

static void cria_tag_com_nome_em_minusculas(void)
{
    Tag *tag = tag_criar("DiV");

    VERIFICAR_TEXTO("div", tag->nome);
    VERIFICAR_INT(0, tag->quantidade_atributos);
    tag_destruir(tag);
}

static void adiciona_atributo_com_nome_e_valor(void)
{
    Tag *tag = tag_criar("a");

    tag_adicionar_atributo(tag, "HREF", "Pagina.html");
    VERIFICAR_INT(1, tag->quantidade_atributos);
    VERIFICAR_TEXTO("href", tag->atributos[0].nome);
    VERIFICAR_TEXTO("Pagina.html", tag->atributos[0].valor);
    tag_destruir(tag);
}

static void adiciona_atributo_sem_valor(void)
{
    Tag *tag = tag_criar("input");

    tag_adicionar_atributo(tag, "disabled", NULL);
    VERIFICAR_TEXTO("disabled", tag->atributos[0].nome);
    VERIFICAR(tag->atributos[0].valor == NULL);
    tag_destruir(tag);
}

static void preserva_a_ordem_de_muitos_atributos(void)
{
    Tag *tag = tag_criar("p");
    char nome[16];

    for (int i = 0; i < 40; i++) {
        snprintf(nome, sizeof nome, "data-%d", i);
        tag_adicionar_atributo(tag, nome, "x");
    }
    VERIFICAR_INT(40, tag->quantidade_atributos);
    VERIFICAR_TEXTO("data-0", tag->atributos[0].nome);
    VERIFICAR_TEXTO("data-39", tag->atributos[39].nome);
    tag_destruir(tag);
}

static void interpreta_lexema_com_aspas_duplas(void)
{
    Tag *tag = tag_criar("a");

    tag_adicionar_atributo_de_lexema(tag, "title=\"Olá, 'mundo' > tudo\"");
    VERIFICAR_TEXTO("title", tag->atributos[0].nome);
    VERIFICAR_TEXTO("Olá, 'mundo' > tudo", tag->atributos[0].valor);
    tag_destruir(tag);
}

static void interpreta_lexema_com_aspas_simples_e_espacos(void)
{
    Tag *tag = tag_criar("p");

    tag_adicionar_atributo_de_lexema(tag, "class \n=\t'a b'");
    VERIFICAR_TEXTO("class", tag->atributos[0].nome);
    VERIFICAR_TEXTO("a b", tag->atributos[0].valor);
    tag_destruir(tag);
}

static void interpreta_lexema_sem_aspas(void)
{
    Tag *tag = tag_criar("img");

    tag_adicionar_atributo_de_lexema(tag, "width=100");
    VERIFICAR_TEXTO("width", tag->atributos[0].nome);
    VERIFICAR_TEXTO("100", tag->atributos[0].valor);
    tag_destruir(tag);
}

static void interpreta_lexema_sem_valor(void)
{
    Tag *tag = tag_criar("input");

    tag_adicionar_atributo_de_lexema(tag, "REQUIRED");
    VERIFICAR_TEXTO("required", tag->atributos[0].nome);
    VERIFICAR(tag->atributos[0].valor == NULL);
    tag_destruir(tag);
}

static void interpreta_lexema_com_valor_vazio(void)
{
    Tag *tag = tag_criar("img");

    tag_adicionar_atributo_de_lexema(tag, "alt=\"\"");
    VERIFICAR_TEXTO("", tag->atributos[0].valor);
    tag_destruir(tag);
}

static void extrai_o_nome_de_uma_tag_de_fechamento(void)
{
    char *nome = tag_extrair_nome_de_fechamento("</DIV \n>");

    VERIFICAR_TEXTO("div", nome);
    free(nome);
}

static void identifica_tags_vazias(void)
{
    VERIFICAR(tag_eh_vazia("br"));
    VERIFICAR(tag_eh_vazia("img"));
    VERIFICAR(tag_eh_vazia("meta"));
    VERIFICAR(tag_eh_vazia("link"));
    VERIFICAR(tag_eh_vazia("hr"));
    VERIFICAR(tag_eh_vazia("input"));
    VERIFICAR(!tag_eh_vazia("p"));
    VERIFICAR(!tag_eh_vazia("b"));
}

static void apenas_br_e_img_contam_como_par_sozinhas(void)
{
    VERIFICAR(tag_conta_como_par_sozinha("br"));
    VERIFICAR(tag_conta_como_par_sozinha("img"));
    VERIFICAR(!tag_conta_como_par_sozinha("meta"));
    VERIFICAR(!tag_conta_como_par_sozinha("hr"));
    VERIFICAR(!tag_conta_como_par_sozinha("p"));
}

static void identifica_tags_em_linha(void)
{
    VERIFICAR(tag_eh_em_linha("b"));
    VERIFICAR(tag_eh_em_linha("a"));
    VERIFICAR(tag_eh_em_linha("span"));
    VERIFICAR(tag_eh_em_linha("strong"));
    VERIFICAR(tag_eh_em_linha("img"));
    VERIFICAR(!tag_eh_em_linha("p"));
    VERIFICAR(!tag_eh_em_linha("div"));
    VERIFICAR(!tag_eh_em_linha("li"));
    VERIFICAR(!tag_eh_em_linha("br"));
}

static void identifica_tags_de_conteudo_bruto(void)
{
    VERIFICAR(tag_tem_conteudo_bruto("script"));
    VERIFICAR(tag_tem_conteudo_bruto("style"));
    VERIFICAR(!tag_tem_conteudo_bruto("p"));
    VERIFICAR(!tag_tem_conteudo_bruto("title"));
}

int main(void)
{
    EXECUTAR(cria_tag_com_nome_em_minusculas);
    EXECUTAR(adiciona_atributo_com_nome_e_valor);
    EXECUTAR(adiciona_atributo_sem_valor);
    EXECUTAR(preserva_a_ordem_de_muitos_atributos);
    EXECUTAR(interpreta_lexema_com_aspas_duplas);
    EXECUTAR(interpreta_lexema_com_aspas_simples_e_espacos);
    EXECUTAR(interpreta_lexema_sem_aspas);
    EXECUTAR(interpreta_lexema_sem_valor);
    EXECUTAR(interpreta_lexema_com_valor_vazio);
    EXECUTAR(extrai_o_nome_de_uma_tag_de_fechamento);
    EXECUTAR(identifica_tags_vazias);
    EXECUTAR(apenas_br_e_img_contam_como_par_sozinhas);
    EXECUTAR(identifica_tags_em_linha);
    EXECUTAR(identifica_tags_de_conteudo_bruto);
    return RESUMO();
}
