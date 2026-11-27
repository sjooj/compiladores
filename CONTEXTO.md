# Contexto do Projeto — Compilador C−

> **Para agentes de IA:** Leia este arquivo antes de mexer no código. Atualize-o junto com `DEVLOG.md` a cada etapa concluída. **Use apenas caminhos relativos.**

---

## 1. Resumo do Projeto
Compilador didático para a linguagem **C−** (Apêndice A do livro de Kenneth C. Louden), implementado em **C++** com **Flex** e **Bison**.

- **Ambiente:** Windows, `g++ 4.7.2`, `flex 2.5.4`, `bison 2.4.1`, `mingw32-make`.
- **Divisão da dupla:**
  - **Pessoa A:** Front-End (`scanner.l`, `parser.y`, `ast.cpp`, `main.cpp`, `README.md`).
  - **Pessoa B:** Back-End/Semântica (`symtab.h/.cpp`, `semantic.h/.cpp`, `tac.h/.cpp`, `exemplos/`).

---

## 2. Estrutura Atual de Diretórios (relativa à raiz do projeto)

```text
compilador_cminus/
├── AGENTS.md           # Diretrizes universais para agentes de IA
├── CLAUDE.md           # Ponteiro para AGENTS.md e CONTEXTO.md
├── GEMINI.md           # Ponteiro para AGENTS.md e CONTEXTO.md
├── CONTEXTO.md         # Este arquivo (mapa vivo do projeto)
├── DEVLOG.md           # Log cronológico de desenvolvimento
├── Makefile            # Build com mingw32-make (alvos: all, test_symtab, clean)
├── ast.h               # Contrato compartilhado da AST (NoAST, TipoNo, TipoDado)
├── symtab.h            # Interface da Tabela de Símbolos
├── symtab.cpp          # Implementação da Tabela de Símbolos (pronta e testada)
├── test_symtab.cpp     # Teste unitário simples da Tabela de Símbolos
└── exemplos/
    ├── valido.cm       # Exemplo C- válido (função, if/else, input/output)
    ├── gcd.cm          # Exemplo clássico do Louden (MDC)
    ├── erro_lex.cm     # Exemplo com erro léxico
    ├── erro_sin.cm     # Exemplo com erro sintático
    └── erro_sem.cm     # Exemplo com erros semânticos
```

---

## 3. Estado das Tasks

### Passo 0 (Setup & Contratos)
- [x] `0.1` Estrutura inicial, `Makefile` e diretrizes (`AGENTS.md`, `CLAUDE.md`, `GEMINI.md`, `CONTEXTO.md`, `DEVLOG.md`)
- [x] `0.2` Contrato `ast.h` definido
- [x] `0.3` Arquivos de exemplo em `exemplos/`

### Trilha A (Pessoa A — Front-End)
- [ ] `A1–A2` `scanner.l` (tokens, comentários, linha, erro léxico)
- [ ] `A3` `ast.cpp` (construtores e liberação)
- [ ] `A4–A5` `parser.y` (gramática C−, AST, `%error-verbose` + recuperação)
- [ ] `A6` Impressão da AST (texto + `ast.dot`)

### Trilha B (Pessoa B — Semântica & TAC)
- [x] `B1` `symtab.h` / `symtab.cpp` (Tabela de Símbolos com `input`/`output` pré-registrados e escopos aninhados)
- [ ] `B2` `semantic.h` / `semantic.cpp` (escopos, duplicatas, variáveis/funções não declaradas)
- [ ] `B3` `semantic.cpp` (checagem de tipos, `main()`, `input()`, `output()`)
- [ ] `B4` `tac.h` / `tac.cpp` (expressões, atribuições, vetores)
- [ ] `B5` `tac.cpp` (`if`/`else`, `while`, funções, `input`/`output`)

### Integração e Entregáveis
- [ ] `I1–I2` `main.cpp` + testes ponta a ponta
- [ ] `E1–E4` `README.md`, saídas de exemplo, relatório e revisão cruzada

---

## 4. Contratos e Decisões Técnicas Atuais
- **AST (`ast.h`):** estrutura única `NoAST` com `tipoNo`, `tipoDado`, `lexema`, `valorInt`, `ehVetor`, `linha` e `std::vector<NoAST*> filhos`.
- **Escopos na Tabela de Símbolos (`symtab.h/.cpp`):** convenção de nomes hierárquicos com `/` (ex.: `"global"`, `"main"`, `"main/b1"`). `buscar()` sobe do escopo mais interno até `"global"`. Todos os símbolos permanecem no `std::vector<Simbolo>` para impressão completa ao final.
- **Pré-definidas:** `input` (`int`, 0 params) e `output` (`void`, 1 param `int`) são inseridas automaticamente no construtor de `TabelaSimbolos`.
