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
