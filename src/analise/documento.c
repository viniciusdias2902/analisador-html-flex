#include "analise/documento.h"

#include <stdlib.h>
#include <string.h>

#include "dominio/conteudo.h"
#include "saida/impressao.h"
#include "util/memoria.h"
#include "dominio/pilha.h"
#include "util/texto.h"

struct Documento {
    FILE *saida;
    Pilha *tags_abertas;
    Estatisticas estatisticas;
    FluxoDeConteudo fluxo;
};

static size_t nivel_atual(const Documento *documento)
{
    return pilha_tamanho(documento->tags_abertas);
}

Documento *documento_criar(FILE *saida)
{
    Documento *documento = memoria_alocar(sizeof *documento);

    documento->saida = saida;
    documento->tags_abertas = pilha_criar();
    estatisticas_iniciar(&documento->estatisticas);
    conteudo_iniciar(&documento->fluxo);
    return documento;
}

void documento_destruir(Documento *documento)
{
    if (documento == NULL) {
        return;
    }
    pilha_destruir(documento->tags_abertas);
    free(documento);
}

void documento_registrar_fonte(Documento *documento, const char *trecho,
                               size_t tamanho)
{
    estatisticas_registrar_trecho(&documento->estatisticas, trecho, tamanho);
}

void documento_declarar(Documento *documento, const char *declaracao,
                        size_t tamanho)
{
    char *normalizada = texto_normalizar(declaracao, tamanho);

    impressao_declaracao(documento->saida, normalizada);
    free(normalizada);
}

void documento_abrir_tag(Documento *documento, const Tag *tag,
                         bool autofechada)
{
    if (!tag_eh_em_linha(tag->nome)) {
        conteudo_quebrar_bloco(&documento->fluxo);
    }
    impressao_abertura(documento->saida, nivel_atual(documento), tag);

    if (tag_conta_como_par_sozinha(tag->nome)) {
        estatisticas_registrar_par(&documento->estatisticas);
    }
    if (!autofechada && !tag_eh_vazia(tag->nome)) {
        pilha_empilhar(documento->tags_abertas, tag->nome);
    }
}

void documento_fechar_tag(Documento *documento, const char *nome)
{
    bool fechou_internas = false;

    if (!pilha_contem(documento->tags_abertas, nome)) {
        return; /* fechamento sem abertura correspondente */
    }

    /* Tags internas deixadas abertas (ex.: <li> sem </li>) fecham junto. */
    while (strcmp(pilha_topo(documento->tags_abertas), nome) != 0) {
        pilha_desempilhar(documento->tags_abertas);
        fechou_internas = true;
    }
    pilha_desempilhar(documento->tags_abertas);

    if (fechou_internas || !tag_eh_em_linha(nome)) {
        conteudo_quebrar_bloco(&documento->fluxo);
    }
    estatisticas_registrar_par(&documento->estatisticas);
    impressao_fechamento(documento->saida, nivel_atual(documento), nome);
}

void documento_adicionar_texto(Documento *documento, const char *texto,
                               size_t tamanho)
{
    char *normalizado = texto_normalizar(texto, tamanho);

    estatisticas_somar_caracteres(
        &documento->estatisticas,
        conteudo_adicionar_texto(&documento->fluxo, texto, tamanho));
    if (normalizado[0] != '\0') {
        impressao_texto(documento->saida, nivel_atual(documento), normalizado);
    }
    free(normalizado);
}

const Estatisticas *documento_estatisticas(const Documento *documento)
{
    return &documento->estatisticas;
}
