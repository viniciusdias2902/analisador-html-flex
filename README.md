# Analisador de código HTML com Flex

Trabalho Prático II da disciplina de Compiladores. O programa percorre um
documento HTML com um analisador léxico gerado pelo **Flex** e apresenta:

- a **estrutura hierárquica** do documento (tags e seus conteúdos);
- a **quantidade de pares de tags**;
- a **quantidade de linhas** do arquivo;
- a **quantidade de caracteres do conteúdo** exibido pela página.

## Como compilar e executar

Requisitos: `gcc`, `flex` e `make`.

```sh
make                          # gera o executável ./analisador
./analisador pagina.html      # analisa um arquivo
./analisador < pagina.html    # sem argumento, lê da entrada padrão
./analisador                  # idem, digitando no teclado (Ctrl+D encerra)
```

Outros alvos do Makefile: `make teste` (executa todos os testes),
`make pacote` (gera `analisador-html.zip` para a entrega) e `make clean`.

## Exemplo

Entrada:

```html
<!DOCTYPE html>
<html lang="pt-BR">
<body>
    <!-- comentários são ignorados -->
    <p>Olá, <b>mundo</b>!<br></p>
    <img src="foto.png" alt="Foto">
</body>
</html>
```

Saída:

```
Estrutura hierárquica do documento:

<!DOCTYPE html>
<html lang="pt-BR">
  <body>
    <p>
      Olá,
      <b>
        mundo
      </b>
      !
      <br>
    </p>
    <img src="foto.png" alt="Foto">
  </body>
</html>

Quantidade de pares de tags HTML: 6;
Quantidade de linhas: 8;
Quantidade de caracteres do conteúdo: 11.
```

Cada nível da hierarquia é recuado em dois espaços. Os textos aparecem dentro
da tag a que pertencem, já sem os espaços usados para formatar o código-fonte.

## Regras adotadas

### Pares de tags

- Cada tag de fechamento que encerra uma tag aberta conta **um par**
  (`<p>...</p>`).
- `<br>` e `<img>` contam **um par cada**, como determina o enunciado, nas
  formas `<br>`, `<br/>` e `<br />`.
- As demais tags sem fechamento (`<meta>`, `<link>`, `<hr>`, `<input>`...)
  aparecem na hierarquia, mas **não** contam como par, pois o enunciado abre
  a exceção apenas para `<br>` e `<img>`.

No exemplo acima: `html`, `body`, `p`, `b`, `br` e `img` = 6 pares.

### Linhas

Total de linhas do arquivo: uma por quebra de linha, mais a última linha
quando o arquivo não termina com quebra. Todas as linhas contam, inclusive as
em branco e as que ficam dentro de comentários, de tags e de scripts.

### Caracteres do conteúdo

Conta-se o texto **efetivamente exibido pela página**, isto é, como o
navegador o apresenta:

- as marcações não contam: tags, atributos, comentários e `DOCTYPE`;
- o conteúdo de `<script>` e `<style>` não conta, pois é código e não texto
  da página;
- sequências de espaços, tabulações e quebras de linha valem **um** espaço, e
  os espaços no início e no fim de cada bloco são descartados. Assim, a
  indentação do código-fonte não altera o resultado;
- o espaço ao redor de tags em linha (`<b>`, `<a>`, `<span>`...) é preservado:
  `Olá, <b>mundo</b>!` é exibido como `Olá, mundo!` e vale 11 caracteres;
- uma letra acentuada (UTF-8) vale um caractere, e uma entidade como `&amp;`
  ou `&#233;` também, pois é exibida como um único símbolo.

## Como o Flex é usado

A especificação está em [src/lexico/analisador.l](src/lexico/analisador.l). As tags são
reconhecidas com **estados exclusivos** do Flex:

| Estado       | Função                                                            |
|--------------|-------------------------------------------------------------------|
| `INITIAL`    | textos, início de tags, tags de fechamento, `DOCTYPE`             |
| `ETIQUETA`   | interior de uma tag de abertura: atributos no formato nome/valor  |
| `COMENTARIO` | interior de `<!-- ... -->`                                        |
| `BRUTO`      | interior de `<script>` e `<style>`                                |

Um atributo é casado pela expressão regular `ATRIBUTO`, que aceita as formas
`nome`, `nome=valor`, `nome="valor"` e `nome='valor'`, com espaços opcionais
em torno do `=`. A macro `YY_USER_ACTION` entrega todo lexema reconhecido ao
contador de linhas, de modo que nenhuma linha escapa da contagem.

O analisador léxico não decide nada sobre hierarquia ou estatísticas: ele
apenas avisa o módulo `documento` sobre cada elemento encontrado.

## Organização do código

Os cabeçalhos ficam em `include/` e as implementações em `src/`, ambos
divididos nas mesmas camadas. Cada camada só depende das que estão acima
dela na lista:

| Camada    | Módulos                                   | Responsabilidade                                  |
|-----------|-------------------------------------------|---------------------------------------------------|
| `util`    | `memoria`, `texto`                        | alocação segura; espaços, UTF-8 e entidades       |
| `dominio` | `tag`, `pilha`, `estatisticas`, `conteudo` | conceitos do HTML e contadores                    |
| `saida`   | `impressao`                               | formatação da hierarquia e das estatísticas       |
| `analise` | `documento`                               | monta a hierarquia e acumula as estatísticas      |
| `lexico`  | `analisador`                              | especificação Flex (análise léxica)               |

```
include/<camada>/*.h      interfaces dos módulos
src/<camada>/*.c          implementações
src/lexico/analisador.l   especificação Flex
src/principal.c           função main: argumentos, entrada e saída
tests/unitarios/          testes unitários, um arquivo por módulo
tests/integracao/         testes do executável com documentos de exemplo
vendor/unity/             framework de testes Unity (cópia local)
Makefile
```

## Testes

O projeto foi desenvolvido com TDD, seguindo o roteiro incremental sugerido
no enunciado (uma tag, todas as tags, textos, hierarquia e estatísticas):
cada funcionalidade tem um commit `test:` com os testes, seguido do commit
`feat:` que os faz passar.

```sh
make teste
```

Esse comando executa os testes unitários de cada módulo, escritos com o
framework [Unity](https://github.com/ThrowTheSwitch/Unity), e os testes de
integração. O Unity está copiado em `vendor/unity/`, então não é preciso
instalar nada além de `gcc`, `flex` e `make`. Os testes de integração rodam
o executável sobre os documentos de
[tests/integracao/casos](tests/integracao/casos) e comparam a saída com a
esperada, lendo tanto de arquivo quanto da entrada padrão.
