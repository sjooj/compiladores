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

## 2026-11-28 — Integração (Pessoa A + Pessoa B) — Front-End integrado, `main.cpp` e testes ponta a ponta (I1 + I2)

### O que foi feito
- Integrados os módulos da Pessoa A (`ast.cpp`, `scanner.l`, `parser.y`) com os módulos da Pessoa B (`symtab`, `semantic`, `tac`).
- Criado `main.cpp` orquestrando o pipeline completo: leitura do arquivo `.cm`, `yyparse()` (scanner + parser + AST), `AnalisadorSemantico` + `TabelaSimbolos`, impressão da Tabela de Símbolos, AST textual + geração de `ast.dot`, e `GeradorTAC` quando não há erros.
- Adicionado `exemplos/sort.cm` (Selection Sort clássico do Apêndice A do Louden) para exercitar vetores globais, parâmetros vetor `int a[]`, blocos aninhados e laços `while`.
- Atualizados `CONTEXTO.md` e `DEVLOG.md`.

### Arquivos criados/alterados
- `main.cpp`
- `exemplos/sort.cm`
- `CONTEXTO.md`
- `DEVLOG.md`

### Validação
- Compilado `compilador.exe` via `mingw32-make` (`bison 2.4.1`, `flex 2.5.4`, `g++ 4.7.2 -Wall -Wextra`) com **0 erros, 0 conflitos e 0 warnings**.
- Testado ponta a ponta em todos os 6 programas de `exemplos/`:
  - `valido.cm`, `gcd.cm` e `sort.cm`: exit code 0, Tabela de Símbolos completa, AST textual + `ast.dot` válidos e TAC no padrão do material de apoio.
  - `erro_lex.cm`: interrompeu imediatamente com `ERRO LEXICO: "@" - LINHA: 4` (exit code 1).
  - `erro_sin.cm`: reportou `ERRO SINTATICO: token inesperado "x", esperado ";" ou "[" - LINHA: 4`, recuperou e continuou a análise (exit code 1).
  - `erro_sem.cm`: reportou os 2 erros semânticos (`x` na linha 4 e `y` na linha 5) no formato exigido (exit code 1).


---

## 2026-12-01 — Integração (Júlia Belmonte + José Vanderlei) — Saídas dos exemplos e Relatório Técnico (E2 + E3)

### O que foi feito
- Removidas referências internas de divisão nos comentários de `ast.h`, `ast.cpp`, `scanner.l`, `parser.y` e `Makefile`.
- Recompilado `compilador.exe`, `test_symtab.exe` e `test_backend.exe` com `mingw32-make` (0 erros, 0 conflitos, 0 warnings) e validados ambos os testes unitários.
- Executado `compilador.exe` sobre os 6 programas em `exemplos/` e salvas as saídas completas (stdout/stderr + arquivos `.dot`) em `saidas/`.
- Redigido `RELATORIO.md` e versão formatada em LaTeX `RELATORIO.tex` contendo documentação dos módulos com snippets, discriminação explícita da participação de Júlia Belmonte e José Vanderlei, tabela/trechos dos testes e apêndice completo com os 12 arquivos do compilador.
- Atualizados `CONTEXTO.md` e `DEVLOG.md`.

### Arquivos criados/alterados
- `ast.h`, `ast.cpp`, `scanner.l`, `parser.y`, `Makefile`
- `saidas/*` (`valido_*`, `gcd_*`, `sort_*`, `erro_lex_saida.txt`, `erro_sin_*`, `erro_sem_*`)
- `RELATORIO.md`, `RELATORIO.tex`
- `CONTEXTO.md`
- `DEVLOG.md`

### Validação
- `mingw32-make clean && mingw32-make all && mingw32-make test_symtab && mingw32-make test_backend`: 0 erros, 0 warnings.
- `test_symtab.exe` e `test_backend.exe`: exit code 0.
- `valido.cm`, `gcd.cm` e `sort.cm`: exit code 0; `erro_lex.cm`, `erro_sin.cm` e `erro_sem.cm`: exit code 1 com as mensagens esperadas.
- Verificado que `RELATORIO.md` contém os 12 arquivos na íntegra no apêndice.
