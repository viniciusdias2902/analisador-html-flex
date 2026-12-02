#include "analise/documento.h"

#include <stdlib.h>
#include <string.h>

#include "dominio/conteudo.h"
#include "util/memoria.h"
#include "util/pilha.h"
#include "util/texto.h"

struct Documento {
    No *raiz;
    Pilha *abertos; /* nós dos elementos abertos; o topo é o mais interno */
    Estatisticas estatisticas;
    FluxoDeConteudo fluxo;
};

/* Nó que recebe o próximo filho: o elemento aberto mais interno, ou a raiz. */
static No *no_atual(const Documento *documento)
{
    No *topo = pilha_topo(documento->abertos);

    return topo != NULL ? topo : documento->raiz;
}

/*
 * Quantos elementos abertos é preciso fechar para encerrar a tag `nome`
 * mais interna, ou 0 se não houver nenhuma tag aberta com esse nome.
 */
static size_t elementos_a_fechar(const Documento *documento, const char *nome)
{
    size_t abertos = pilha_tamanho(documento->abertos);

    for (size_t profundidade = 0; profundidade < abertos; profundidade++) {
        const No *no = pilha_consultar(documento->abertos, profundidade);

        if (strcmp(no->tag->nome, nome) == 0) {
            return profundidade + 1;
        }
    }
    return 0;
}

Documento *documento_criar(void)
{
    Documento *documento = memoria_alocar(sizeof *documento);

    documento->raiz = arvore_criar();
    documento->abertos = pilha_criar();
    estatisticas_iniciar(&documento->estatisticas);
    conteudo_iniciar(&documento->fluxo);
    return documento;
}

void documento_destruir(Documento *documento)
{
    if (documento == NULL) {
        return;
    }
    pilha_destruir(documento->abertos);
    arvore_destruir(documento->raiz);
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

    arvore_adicionar_declaracao(no_atual(documento), normalizada);
    free(normalizada);
}

void documento_abrir_tag(Documento *documento, const Tag *tag,
                         bool autofechada)
{
    No *no = arvore_adicionar_elemento(no_atual(documento), tag);

    if (!tag_eh_em_linha(tag->nome)) {
        conteudo_quebrar_bloco(&documento->fluxo);
    }
    if (tag_conta_como_par_sozinha(tag->nome)) {
        estatisticas_registrar_par(&documento->estatisticas);
    }
    if (!autofechada && !tag_eh_vazia(tag->nome)) {
        pilha_empilhar(documento->abertos, no);
    }
}

void documento_fechar_tag(Documento *documento, const char *nome)
{
    size_t a_fechar = elementos_a_fechar(documento, nome);

    if (a_fechar == 0) {
        return; /* fechamento sem abertura correspondente */
    }

    /* Tags internas deixadas abertas (ex.: <li> sem </li>) fecham junto. */
    for (size_t i = 0; i < a_fechar; i++) {
        pilha_desempilhar(documento->abertos);
    }
    if (a_fechar > 1 || !tag_eh_em_linha(nome)) {
        conteudo_quebrar_bloco(&documento->fluxo);
    }
    estatisticas_registrar_par(&documento->estatisticas);
}

void documento_adicionar_texto(Documento *documento, const char *texto,
                               size_t tamanho)
{
    char *normalizado = texto_normalizar(texto, tamanho);

    estatisticas_somar_caracteres(
        &documento->estatisticas,
        conteudo_adicionar_texto(&documento->fluxo, texto, tamanho));
    if (normalizado[0] != '\0') {
        arvore_adicionar_texto(no_atual(documento), normalizado);
    }
    free(normalizado);
}

const No *documento_arvore(const Documento *documento)
{
    return documento->raiz;
}

const Estatisticas *documento_estatisticas(const Documento *documento)
{
    return &documento->estatisticas;
}
