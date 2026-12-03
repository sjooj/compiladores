# Log de Desenvolvimento (DEVLOG)

Registro cronológico de alterações. Sempre incluir data, papel (Pessoa A/B), resumo, arquivos alterados (caminhos relativos) e validação.

---

## 2026-11-26 — Pessoa B — Setup inicial, diretrizes de agentes e Tabela de Símbolos (Passo 0 + B1)

### O que foi feito
- Criadas as diretrizes de desenvolvimento para agentes de IA (`AGENTS.md`, `CLAUDE.md`, `GEMINI.md`) e os arquivos vivos `CONTEXTO.md` e `DEVLOG.md`.
- Criado o contrato compartilhado da AST (`ast.h`) e o `Makefile` base para `mingw32-make` (`g++`, `flex`, `bison`).
- Criados 5 arquivos de exemplo em C− na pasta `exemplos/` (`valido.cm`, `gcd.cm`, `erro_lex.cm`, `erro_sin.cm`, `erro_sem.cm`).
- Implementada a Tabela de Símbolos (`symtab.h`, `symtab.cpp`) com:
  - Registro automático de `input()` e `output()`;
  - Detecção de duplicatas no mesmo escopo (`existeNoEscopo`, `inserir`);
  - Busca hierárquica em escopos aninhados + fallback para `"global"` (`buscar`);
  - Impressão formatada completa (`imprimir`).
- Criado teste unitário simples (`test_symtab.cpp`).

### Arquivos criados/alterados
- `AGENTS.md`
- `CLAUDE.md`
- `GEMINI.md`
- `CONTEXTO.md`
- `DEVLOG.md`
- `Makefile`
- `ast.h`
- `symtab.h`
- `symtab.cpp`
- `test_symtab.cpp`
- `exemplos/valido.cm`
- `exemplos/gcd.cm`
- `exemplos/erro_lex.cm`
- `exemplos/erro_sin.cm`
- `exemplos/erro_sem.cm`

### Validação
- Compilado e executado com `mingw32-make test_symtab && ./test_symtab.exe` usando `g++ 4.7.2 -Wall -Wextra`.
- Resultado: zero warnings, todas as asserções passaram e a tabela foi impressa corretamente.

---

## 2026-11-27 — Pessoa B — Analisador Semântico (B2 + B3) e Gerador de TAC (B4 + B5)

### O que foi feito
- Integradas em `CONTEXTO.md` as convenções do material de apoio do professor (`GCI` Seção 2 e `AAS`).
- Implementado o Analisador Semântico (`semantic.h`, `semantic.cpp`) percorrendo `NoAST*` e verificando:
  - Declarações duplicadas no mesmo escopo e escopos aninhados;
  - Proibição de variáveis/parâmetros `void`;
  - Uso de variáveis/funções não declaradas;
  - Compatibilidade de tipos em expressões, atribuições, indexação de vetores, `return` e chamadas (`input`, `output` e funções do usuário);
  - Existência da função `main()` sem parâmetros;
  - Emissão no formato exato `ERRO SEMANTICO: identificador "id" - LINHA: X`.
- Implementado o Gerador de Código Intermediário em 3 endereços (`tac.h`, `tac.cpp`) seguindo a Seção 2 do material `GCI` do professor:
  - Temporários `t1, t2...`, rótulos `_L1:, _L2:`, funções `L_<nome>:`;
  - Expressões aritméticas (`t1 = a + b`) e relacionais (`t1 = (a == b)`);
  - Controle de fluxo (`if`, `if-else`, `while`) com `ifFalse` e `goto`;
  - Acesso indexado a vetores com deslocamento `* 4` (`t1 = i * 4`, `v[t1]`);
  - Chamadas (`param`, `t = call f, n`, suporte a chamadas encadeadas e `output t`).
- Criado teste integrado isolado da Trilha B (`test_backend.cpp`) e alvo `test_backend` no `Makefile`.

### Arquivos criados/alterados
- `semantic.h`
- `semantic.cpp`
- `tac.h`
- `tac.cpp`
- `test_backend.cpp`
- `Makefile`
- `CONTEXTO.md`
- `DEVLOG.md`

### Validação
- Compilado e executado com `mingw32-make test_backend && ./test_backend.exe` (`g++ 4.7.2 -Wall -Wextra`).
- Resultado: zero warnings; Teste 1 (programa válido com função, `if`/`else`, `while`, vetor, `input`/`output`) gerou Tabela de Símbolos e TAC corretos; Teste 2 detectou os 6 erros semânticos esperados no formato exato.

---

## 2026-11-27 — Pessoa A — Front-End completo (A1–A6), integração (I1–I2) e README (E1)

### O que foi feito
- Scanner em Flex (`scanner.l`): palavras-chave, `ID`, `NUM`, operadores, delimitadores, comentários `/* */` com contagem de linha, lista de tokens e erro léxico que interrompe a compilação (inclusive comentário não fechado e `ID` misturado com dígitos).
- Parser em Bison (`parser.y`): gramática C− completa do Louden, construção da AST conforme `ast.h`, `else` pendurado resolvido por precedência, mensagens `%error-verbose` reformatadas para o padrão do enunciado e recuperação de erros com `error` (declarações, comandos e nível global).
- `ast.cpp`: `criarNo`, `adicionarFilho` (ignora `NULL`), `liberarAST`, impressão textual indentada e geração de `ast.dot` (Graphviz).
- `main.cpp`: encadeia scanner → parser → semântico → saídas (tokens, Tabela de Símbolos, AST texto + `.dot`, TAC).
- `README.md` com instruções de compilação/execução, formato das saídas e decisões de projeto.
- Nenhuma assinatura de `ast.h` nem o `Makefile` foram alterados.

### Arquivos criados/alterados
- `scanner.l`
- `parser.y`
- `ast.cpp`
- `main.cpp`
- `README.md`
- `CONTEXTO.md`
- `DEVLOG.md`

### Validação
- `mingw32-make` (com `MinGW/msys/1.0/bin` no `PATH`): compila com `-Wall -Wextra`, sem warnings e sem conflitos no Bison.
- `exemplos/gcd.cm` e `exemplos/valido.cm`: tabela, AST e TAC corretos (exit 0).
- `exemplos/erro_lex.cm` → `ERRO LEXICO: "@" - LINHA: 4`; `exemplos/erro_sin.cm` → um único erro sintático (recuperação sem cascata); `exemplos/erro_sem.cm` → erros em `x` (linha 4) e `y` (linha 5).
- Testes extras: vetores globais/parâmetros `int a[]`, `while`, `if` aninhado com `else ;`, comentário não fechado, vários erros sintáticos no mesmo arquivo.
- `mingw32-make test_backend` continua passando.

---

## 2026-12-03 — Pessoa A — Bateria de testes estilo apresentação e ajustes

### O que foi feito
- Rodados os programas de teste usados em anos anteriores (ordenação por seleção com e sem erro, MDC, `if`, `if-else`, `while`, `while`+`if`, aritmética) e uma bateria própria com erros léxicos, sintáticos e semânticos.
- `parser.y`: novas regras de recuperação (`tipo ID ( error ) bloco` e `error bloco`) que eliminam erros em cascata. Exemplo: `int a[], in low` passou de 10 mensagens para 1. Mensagem `esperado "}"` quando o arquivo termina com um bloco aberto.
- `semantic.cpp` (ajuste pequeno na parte da Pessoa B): `main` precisa ser a última declaração e ter a forma `void main(void)`. Sem `main`, o erro não sai mais com `LINHA: 0`.
- `main.cpp`: sem argumentos, lê `input.txt`; imprime o nome do arquivo compilado.
- `README.md`: atualizado com as mudanças.

### Arquivos alterados
- `parser.y`
- `semantic.cpp`
- `main.cpp`
- `README.md`
- `CONTEXTO.md`
- `DEVLOG.md`

### Validação
- `mingw32-make` sem warnings e sem conflitos; `test_backend` continua passando.
- 10 programas válidos com exit 0; cada caso de erro gera exatamente a mensagem esperada, sem cascata.

---

## 2026-12-03 — Pessoa A — Testes por fase (lex/par/sem/tac) e ajustes no léxico

### O que foi feito
- Rodados 17 programas de teste separados por fase (léxico, sintático, semântico e TAC), usados por outro grupo da turma. Todos deram o resultado esperado: palavras reservadas × identificadores (`iff`, `Int`), comentário com `/*` dentro, precedência e associatividade à esquerda (`a - b - c` = `(a - b) - c`), escopos com sombreamento, variável fora do bloco, redeclaração.
- `scanner.l`: caractere UTF-8 (ex.: `ã`) agora aparece inteiro na mensagem de erro léxico, e não um byte quebrado.
- `parser.y`: `NUM` normalizado (`001` vira `1` na AST e no TAC).

### Arquivos alterados
- `scanner.l`
- `parser.y`
- `CONTEXTO.md`
- `DEVLOG.md`

### Validação
- `mingw32-make` sem warnings e sem conflitos; `test_backend` passando.
- Regressão de 51 programas (válidos e com erros léxicos, sintáticos e semânticos): todos com o código de saída e a mensagem esperados.

