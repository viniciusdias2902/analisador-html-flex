/*
 * Estatísticas pedidas pelo enunciado: quantidade de linhas do arquivo, de
 * pares de tags e de caracteres do conteúdo textual.
 */
#ifndef ESTATISTICAS_H
#define ESTATISTICAS_H

#include <stdbool.h>
#include <stddef.h>

typedef struct {
    size_t quebras_de_linha;
    bool termina_em_linha_incompleta; /* há bytes após a última quebra */
    size_t pares;
    size_t caracteres;
} Estatisticas;

void estatisticas_iniciar(Estatisticas *estatisticas);

/*
 * Registra um trecho do arquivo-fonte para a contagem de linhas. Todo o
 * arquivo deve passar por aqui, na ordem em que é lido.
 */
void estatisticas_registrar_trecho(Estatisticas *estatisticas,
                                   const char *trecho, size_t tamanho);

void estatisticas_registrar_par(Estatisticas *estatisticas);
void estatisticas_somar_caracteres(Estatisticas *estatisticas,
                                   size_t quantidade);

/*
 * Total de linhas: uma por quebra de linha, mais a última linha quando o
 * arquivo não termina em quebra.
 */
size_t estatisticas_linhas(const Estatisticas *estatisticas);
size_t estatisticas_pares(const Estatisticas *estatisticas);
size_t estatisticas_caracteres(const Estatisticas *estatisticas);

#endif /* ESTATISTICAS_H */
