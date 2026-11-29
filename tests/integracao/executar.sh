#!/bin/sh
# Testes de integração: executam o programa compilado e comparam sua saída
# com a esperada.
#
# Uso: tests/integracao/executar.sh ./analisador

programa=${1:?informe o caminho do executável}
casos=$(dirname "$0")/casos
temporario=$(mktemp -d)
trap 'rm -rf "$temporario"' EXIT

executados=0
falhos=0

aprovar() {
    executados=$((executados + 1))
    echo "  [ok] $1"
}

reprovar() {
    executados=$((executados + 1))
    falhos=$((falhos + 1))
    echo "  [FALHOU] $1"
}

# Compara a saída obtida ($2) com a esperada ($3).
comparar() {
    if diff -u "$3" "$2" > "$temporario/diferenca"; then
        aprovar "$1"
    else
        reprovar "$1"
        sed 's/^/      /' "$temporario/diferenca"
    fi
}

for entrada in "$casos"/*.html; do
    nome=$(basename "$entrada" .html)
    esperado=$casos/$nome.esperado

    "$programa" "$entrada" > "$temporario/saida" 2> "$temporario/erros"
    comparar "$nome: arquivo como argumento" "$temporario/saida" "$esperado"

    "$programa" < "$entrada" > "$temporario/saida" 2> "$temporario/erros"
    comparar "$nome: leitura da entrada padrão" "$temporario/saida" "$esperado"
done

if "$programa" "$casos/nao_existe.html" > "$temporario/saida" 2> "$temporario/erros"; then
    reprovar "arquivo inexistente: deveria terminar com erro"
elif [ -s "$temporario/saida" ] || ! grep -q "nao_existe.html" "$temporario/erros"; then
    reprovar "arquivo inexistente: mensagem deve ir para a saída de erro"
else
    aprovar "arquivo inexistente: termina com erro e mensagem"
fi

if "$programa" a.html b.html > "$temporario/saida" 2> "$temporario/erros"; then
    reprovar "argumentos demais: deveria terminar com erro"
elif ! grep -q "Uso:" "$temporario/erros"; then
    reprovar "argumentos demais: deveria explicar o uso"
else
    aprovar "argumentos demais: termina com erro e explica o uso"
fi

echo "  $executados teste(s), $falhos falha(s)"
[ "$falhos" -eq 0 ]
