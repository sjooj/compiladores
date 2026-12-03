# Compilador C−

Compilador didático para a linguagem **C−** (Apêndice A de *Compiler Construction: Principles and Practice*, Kenneth C. Louden), feito em **C++** com **Flex** e **Bison**.

Etapas implementadas:

1. **Scanner** (`scanner.l`): tokens com número de linha, comentários `/* */` e erro léxico.
2. **Parser + AST** (`parser.y`, `ast.cpp`): gramática C−, construção da AST, recuperação de erros sintáticos.
3. **Tabela de Símbolos** (`symtab.cpp`): nome, tipo, categoria, escopo e linha.
4. **Analisador Semântico** (`semantic.cpp`): variáveis não declaradas, duplicatas, tipos, `main()`, `input()`, `output()`.
5. **Código Intermediário** (`tac.cpp`): código de três endereços, sem otimizações.

---

## Requisitos

- `g++` (MinGW), `flex`, `bison` e `mingw32-make` (Windows).
- No MinGW, `flex` e `bison` ficam em `C:\MinGW\msys\1.0\bin`. Se eles não forem encontrados, adicione essa pasta ao `PATH` antes de compilar:

```powershell
$env:PATH = "C:\MinGW\msys\1.0\bin;C:\MinGW\bin;$env:PATH"
```

## Compilação

```powershell
mingw32-make
```

Gera `compilador.exe`. Outros alvos:

| Alvo | O que faz |
|------|-----------|
| `mingw32-make test_symtab` | Teste isolado da Tabela de Símbolos |
| `mingw32-make test_backend` | Teste isolado de Semântico + TAC (AST montada à mão) |
| `mingw32-make clean` | Remove executáveis e arquivos gerados |

## Execução

```powershell
.\compilador.exe exemplos\gcd.cm
```

Sem argumentos, o compilador lê o arquivo `input.txt` da pasta atual.

Opcionalmente, o segundo argumento define o nome do arquivo Graphviz (padrão: `ast.dot`):

```powershell
.\compilador.exe exemplos\gcd.cm saida.dot
```

Para gerar a imagem da AST (requer Graphviz instalado):

```powershell
dot -Tpng ast.dot -o ast.png
```

### Saída

Em `stdout`, nesta ordem:

1. Sequência de tokens com número de linha;
2. Tabela de Símbolos completa;
3. AST em formato textual (e o arquivo `.dot`);
4. Código Intermediário (três endereços).

Mensagens de erro vão para `stderr`, e o programa termina com código `1`:

| Tipo | Formato | Comportamento |
|------|---------|---------------|
| Léxico | `ERRO LEXICO: "lexema" - LINHA: X` | Interrompe na hora |
| Sintático | `ERRO SINTATICO: token inesperado "token", esperado "token" - LINHA: X` | Recupera (descarta até `;` ou `}`) e continua procurando erros; não roda semântico/TAC |
| Semântico | `ERRO SEMANTICO: identificador "id" - LINHA: X` | Lista todos; imprime tabela e AST, mas não gera TAC |

## Exemplos

A pasta `exemplos/` traz programas válidos (`valido.cm`, `gcd.cm`) e um programa para cada tipo de erro (`erro_lex.cm`, `erro_sin.cm`, `erro_sem.cm`).

Trecho da saída de `exemplos\gcd.cm`:

```text
=========== CODIGO INTERMEDIARIO (TAC) ============
L_gcd:
t1 = (v == 0)
ifFalse t1 goto _L1
return u
goto _L2
_L1:
t2 = u / v
t3 = t2 * v
t4 = u - t3
param v
param t4
t5 = call gcd, 2
return t5
_L2:
...
```

Saída de `exemplos\erro_sin.cm`:

```text
ERRO SINTATICO: token inesperado "x", esperado ";" ou "[" - LINHA: 4
```

## Decisões de projeto (Front-End)

- **Identificadores e números** seguem Louden: `ID = letra+`, `NUM = dígito+`. Sequências misturadas como `x1` ou `10abc` geram erro léxico.
- **Comentário não fechado** gera `ERRO LEXICO: "/*"` na linha onde ele foi aberto.
- **Mensagens sintáticas**: o Bison com `%error-verbose` gera `syntax error, unexpected X, expecting Y or Z`; o `yyerror` reescreve isso no formato do enunciado. Os tokens têm apelidos (`";"`, `"identificador"`…) para a mensagem ficar legível.
- **Recuperação sintática** com o token `error` do Bison: declarações de variável (`tipo error ;`), lista de parâmetros (`tipo ID ( error ) bloco`), comandos (`error ;` e `error bloco`, por exemplo `if (x < 1 { ... }`) e declarações globais (`error ;` / `error }`). Assim, um erro gera uma única mensagem, sem erros em cascata.
- **"Else pendurado"**: resolvido com precedência (`%nonassoc MENOS_QUE_ELSE` / `ELSE`), associando o `else` ao `if` mais próximo, sem conflitos no Bison.
- **AST limpa**: parênteses, `termo` e `fator` não viram nós. Um comando vazio `;` não gera nó, exceto como corpo de `if`/`while`, onde vira um `Bloco` vazio.

## Estrutura

| Arquivo | Responsável | Conteúdo |
|---------|-------------|----------|
| `scanner.l` | Pessoa A | Analisador léxico (Flex) |
| `parser.y` | Pessoa A | Gramática C− e construção da AST (Bison) |
| `ast.h` | Compartilhado | Estrutura `NoAST` |
| `ast.cpp` | Pessoa A | Criação, liberação e impressão (texto/.dot) da AST |
| `main.cpp` | Pessoa A | Encadeia todas as fases |
| `symtab.h/.cpp` | Pessoa B | Tabela de Símbolos |
| `semantic.h/.cpp` | Pessoa B | Analisador Semântico |
| `tac.h/.cpp` | Pessoa B | Gerador de código de três endereços |
| `exemplos/` | Pessoa B | Programas C− de teste |
| `Makefile` | Compartilhado | Build |
