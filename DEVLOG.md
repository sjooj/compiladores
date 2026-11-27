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
