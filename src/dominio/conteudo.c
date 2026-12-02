#include "dominio/conteudo.h"

#include "util/texto.h"

void conteudo_iniciar(FluxoDeConteudo *fluxo)
{
    fluxo->ha_texto_no_bloco = false;
    fluxo->espaco_pendente = false;
}

size_t conteudo_adicionar_texto(FluxoDeConteudo *fluxo, const char *texto,
                                size_t tamanho)
{
    size_t exibidos = 0;
    size_t i = 0;

    while (i < tamanho) {
        if (texto_eh_espaco(texto[i])) {
            /* Só vira caractere se houver texto antes e depois dele. */
            fluxo->espaco_pendente = fluxo->ha_texto_no_bloco;
            i++;
            continue;
        }
        if (fluxo->espaco_pendente) {
            exibidos++;
            fluxo->espaco_pendente = false;
        }
        exibidos++;
        fluxo->ha_texto_no_bloco = true;
        i += texto_tamanho_do_caractere(texto + i, tamanho - i);
    }
    return exibidos;
}

void conteudo_quebrar_bloco(FluxoDeConteudo *fluxo)
{
    fluxo->ha_texto_no_bloco = false;
    fluxo->espaco_pendente = false;
}
