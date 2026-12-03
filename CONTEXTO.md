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
├── README.md           # Instrucoes de compilacao/execucao e decisoes de projeto
├── Makefile            # Build com mingw32-make (alvos: all, test_symtab, test_backend, clean)
├── scanner.l           # Analisador lexico (Flex) + lista de tokens
├── parser.y            # Gramatica C- (Bison), construcao da AST e recuperacao de erros
├── ast.h               # Contrato compartilhado da AST (NoAST, TipoNo, TipoDado)
├── ast.cpp             # Criacao, liberacao e impressao da AST (texto + .dot)
├── main.cpp            # Ponto de entrada: encadeia todas as fases
├── symtab.h            # Interface da Tabela de Símbolos
├── symtab.cpp          # Implementação da Tabela de Símbolos
├── semantic.h          # Interface do Analisador Semântico
├── semantic.cpp        # Implementação do Analisador Semântico
├── tac.h               # Interface do Gerador de Código Intermediário (3 endereços)
├── tac.cpp             # Implementação do Gerador de TAC (padrão do material de apoio)
├── test_symtab.cpp     # Teste unitário isolado da Tabela de Símbolos
├── test_backend.cpp    # Teste integrado isolado da Trilha B (SymTab + Semântico + TAC)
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
- [x] `A1–A2` `scanner.l` (tokens, comentários, linha, erro léxico)
- [x] `A3` `ast.cpp` (construtores e liberação)
- [x] `A4–A5` `parser.y` (gramática C−, AST, `%error-verbose` + recuperação)
- [x] `A6` Impressão da AST (texto + `ast.dot`)

### Trilha B (Pessoa B — Semântica & TAC)
- [x] `B1` `symtab.h` / `symtab.cpp` (Tabela de Símbolos com `input`/`output` pré-registrados e escopos aninhados)
- [x] `B2` `semantic.h` / `semantic.cpp` (escopos, duplicatas, variáveis/funções não declaradas)
- [x] `B3` `semantic.cpp` (checagem de tipos, `main()`, `input()`, `output()`, vetores e `return`)
- [x] `B4` `tac.h` / `tac.cpp` (expressões, atribuições, vetores com deslocamento `* 4`)
- [x] `B5` `tac.cpp` (`if`/`else`, `while`, funções, chamadas encadeadas, `input`/`output`)

### Integração e Entregáveis
- [x] `I1–I2` `main.cpp` + testes ponta a ponta (todos os `exemplos/` com o resultado esperado)
- [x] `E1` `README.md`
- [ ] `E2–E4` Saídas de exemplo salvas, relatório (com participação de cada membro) e revisão cruzada

---

## 4. Contratos e Convenções Técnicas

- **AST (`ast.h`):** estrutura única `NoAST` com `tipoNo`, `tipoDado`, `lexema`, `valorInt`, `ehVetor`, `linha` e `std::vector<NoAST*> filhos`.
  - Alinhada ao material `AAS` do professor: árvore abstrata limpa, sem nós redundantes (`termo`, `fator`, parênteses).
- **Tabela de Símbolos (`symtab.h/.cpp`):**
  - Escopos hierárquicos com `/` (`"global"`, `"main"`, `"main/b1"`). `buscar()` sobe do escopo mais interno até `"global"`.
  - Todos os símbolos permanecem armazenados para impressão completa ao final da compilação.
  - `input` (`int`, 0 params) e `output` (`void`, 1 param `int`) são pré-registrados automaticamente.
- **Analisador Semântico (`semantic.h/.cpp`):**
  - Percorre `NoAST*` verificando duplicatas no mesmo escopo, variáveis `void`, uso sem declaração, compatibilidade de tipos em expressões/atribuições/vetores/`return`, chamadas (`input`, `output` e funções do usuário) e presença de `main()`.
  - Mensagem exata: `ERRO SEMANTICO: identificador "id" - LINHA: X` (impressa em `stderr`).
- **Código Intermediário — TAC (`tac.h/.cpp`, seguindo Seção 2 do material `GCI` do professor):**
  - Temporários: `t1`, `t2`, ... | Rótulos: `_L1:`, `_L2:` | Funções: `L_<nome>:`
  - Expressões: `t1 = a + b` e relacionais `t1 = (a == b)`
  - Controle de fluxo com `ifFalse`: `ifFalse t1 goto _L1` e `goto _L2`
  - Acesso indexado em vetores (4 bytes por `int`): `t1 = i * 4`, leitura `t2 = v[t1]`, escrita `v[t1] = t2`
  - Chamadas: avalia argumentos antes de emitir `param arg`, depois `t = call f, n` (ou `call f, n` se `void`); para `output(x)`, emite `output x` (conforme exemplo do enunciado).
- **Scanner (`scanner.l`):**
  - `ID = letra+`, `NUM = dígito+` (Louden); sequências mistas (`x1`, `10abc`) e caracteres inválidos geram erro léxico e `exit(1)`.
  - Comentário `/* */` não fechado: `ERRO LEXICO: "/*"` na linha de abertura.
  - Caractere acentuado fora de comentário (UTF-8, ex.: `ã`) gera erro léxico com o caractere inteiro (`%option 8bit`).
  - Números são normalizados no parser: `001` vira `1` na AST e no TAC (a lista de tokens mostra o lexema original).
  - Global `int linha`; ID/NUM passam `InfoToken {lexema, linha}` (definido em `%code requires` do `parser.y`); demais tokens passam só a linha. `imprimirTokens()` imprime a sequência de tokens.
- **Parser (`parser.y`):**
  - Globais exportadas: `NoAST* raizAST`, `int totalErrosSintaticos`.
  - `yyerror` reescreve a mensagem do `%error-verbose` no formato do enunciado (tokens com alias, ex.: `PVIRG ";"`).
  - Recuperação com `error`: `tipo error ;` (decl. de variável), `tipo ID ( error ) bloco` (parâmetros), `error ;` e `error bloco` (comando), `error ;`/`error }` (decl. global). Nenhum conflito no Bison.
  - Sem lista de esperados no `%error-verbose` e token `fim de arquivo` → mensagem `esperado "}"`.
  - Comando vazio `;` vira `NULL` (ignorado por `adicionarFilho`), exceto como corpo de `if`/`while`, onde vira `NO_BLOCO` vazio.
  - Parâmetros e argumentos são filhos diretos de `NO_DECL_FUNC`/`NO_CHAMADA` (nós auxiliares temporários são desmontados).
- **Regra de `main` (`semantic.cpp`):** a última declaração deve ser `void main(void)`; senão `ERRO SEMANTICO: identificador "main"` (linha da `main` ou da última declaração, nunca 0).
- **Driver (`main.cpp`):** `compilador.exe <arquivo.cm> [saida.dot]`; sem argumentos lê `input.txt`. Erro sintático → para antes do semântico. Erro semântico → imprime Tabela e AST, mas não gera TAC. Erros em `stderr`, código de saída 1.
- **Toolchain real verificado:** `g++ 6.3.0` (MinGW), `flex 2.5.35` e `bison 2.4.2` em `MinGW/msys/1.0/bin` (precisa estar no `PATH`).
