#include "dominio/estatisticas.h"

void estatisticas_iniciar(Estatisticas *estatisticas)
{
    estatisticas->quebras_de_linha = 0;
    estatisticas->termina_em_linha_incompleta = false;
    estatisticas->pares = 0;
    estatisticas->caracteres = 0;
}

void estatisticas_registrar_trecho(Estatisticas *estatisticas,
                                   const char *trecho, size_t tamanho)
{
    for (size_t i = 0; i < tamanho; i++) {
        if (trecho[i] == '\n') {
            estatisticas->quebras_de_linha++;
        }
    }
    if (tamanho > 0) {
        estatisticas->termina_em_linha_incompleta =
            trecho[tamanho - 1] != '\n';
    }
}

void estatisticas_registrar_par(Estatisticas *estatisticas)
{
    estatisticas->pares++;
}

void estatisticas_somar_caracteres(Estatisticas *estatisticas,
                                   size_t quantidade)
{
    estatisticas->caracteres += quantidade;
}

size_t estatisticas_linhas(const Estatisticas *estatisticas)
{
    return estatisticas->quebras_de_linha +
           (estatisticas->termina_em_linha_incompleta ? 1 : 0);
}

size_t estatisticas_pares(const Estatisticas *estatisticas)
{
    return estatisticas->pares;
}

size_t estatisticas_caracteres(const Estatisticas *estatisticas)
{
    return estatisticas->caracteres;
}
