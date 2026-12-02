#include "util/texto.h"

#include <ctype.h>

#include "util/memoria.h"

/* Maior entidade aceita, contando o '&' e o ';' (ex.: &CounterClockwiseContourIntegral;). */
#define TAMANHO_MAXIMO_DA_ENTIDADE 40

static bool eh_continuacao_utf8(char byte)
{
    return ((unsigned char)byte & 0xC0) == 0x80;
}

/*
 * Tamanho da entidade que começa em `texto` (que aponta para um '&'), ou 0
 * se o trecho não formar uma entidade: &nome; &#decimal; ou &#xhexa;.
 */
static size_t tamanho_da_entidade(const char *texto, size_t restante)
{
    size_t limite = restante < TAMANHO_MAXIMO_DA_ENTIDADE
                        ? restante
                        : TAMANHO_MAXIMO_DA_ENTIDADE;
    size_t inicio_do_corpo = 1;
    size_t i;

    if (limite > 1 && texto[1] == '#') {
        inicio_do_corpo = 2;
    }
    i = inicio_do_corpo;
    while (i < limite && isalnum((unsigned char)texto[i])) {
        i++;
    }
    if (i == inicio_do_corpo || i == limite || texto[i] != ';') {
        return 0;
    }
    return i + 1;
}

bool texto_eh_espaco(char caractere)
{
    return caractere == ' ' || caractere == '\t' || caractere == '\n' ||
           caractere == '\r' || caractere == '\f';
}

char *texto_normalizar(const char *texto, size_t tamanho)
{
    char *resultado = memoria_alocar(tamanho + 1);
    size_t escritos = 0;
    bool espaco_pendente = false;

    for (size_t i = 0; i < tamanho; i++) {
        if (texto_eh_espaco(texto[i])) {
            espaco_pendente = escritos > 0;
            continue;
        }
        if (espaco_pendente) {
            resultado[escritos++] = ' ';
            espaco_pendente = false;
        }
        resultado[escritos++] = texto[i];
    }
    resultado[escritos] = '\0';
    return resultado;
}

size_t texto_tamanho_do_caractere(const char *texto, size_t restante)
{
    size_t tamanho = 1;

    if (texto[0] == '&') {
        size_t entidade = tamanho_da_entidade(texto, restante);

        return entidade > 0 ? entidade : 1;
    }
    if (((unsigned char)texto[0] & 0x80) != 0) {
        while (tamanho < restante && tamanho < 4 &&
               eh_continuacao_utf8(texto[tamanho])) {
            tamanho++;
        }
    }
    return tamanho;
}
