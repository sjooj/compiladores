#include <iostream>
#include <cassert>
#include "ast.h"
#include "symtab.h"
#include "semantic.h"
#include "tac.h"

// Helper simples para montar nos da AST no teste (sem depender do ast.cpp da Pessoa A)
static NoAST* no(TipoNo tipo, const std::string& lex, int linha, TipoDado td = TIPO_INDEFINIDO) {
    NoAST* n = new NoAST();
    n->tipoNo = tipo;
    n->lexema = lex;
    n->linha = linha;
    n->tipoDado = td;
    return n;
}

static void add(NoAST* pai, NoAST* filho) {
    pai->filhos.push_back(filho);
}

static void liberar(NoAST* r) {
    if (!r) return;
    for (size_t i = 0; i < r->filhos.size(); ++i) liberar(r->filhos[i]);
    delete r;
}

// Teste 1: Programa C- valido com funcao, if/else, while, vetor, input e output
static void testarProgramaValido() {
    std::cout << "\n>>> TESTE 1: Programa Valido <<<\n";

    NoAST* prog = no(NO_PROGRAMA, "program", 1);

    // int soma(int a, int b) { int res; res = a + b; return res; }
    NoAST* fnSoma = no(NO_DECL_FUNC, "soma", 1, TIPO_INT);
    add(fnSoma, no(NO_PARAM, "a", 1, TIPO_INT));
    add(fnSoma, no(NO_PARAM, "b", 1, TIPO_INT));
    NoAST* blocoSoma = no(NO_BLOCO, "bloco", 1);
    add(blocoSoma, no(NO_DECL_VAR, "res", 2, TIPO_INT));
    NoAST* atribRes = no(NO_ATRIB, "=", 3);
    add(atribRes, no(NO_VAR, "res", 3));
    NoAST* opSoma = no(NO_OP_BIN, "+", 3);
    add(opSoma, no(NO_VAR, "a", 3));
    add(opSoma, no(NO_VAR, "b", 3));
    add(atribRes, opSoma);
    add(blocoSoma, atribRes);
    NoAST* retSoma = no(NO_RETURN, "return", 4);
    add(retSoma, no(NO_VAR, "res", 4));
    add(blocoSoma, retSoma);
    add(fnSoma, blocoSoma);
    add(prog, fnSoma);

    // void main(void) { int x; int v[10]; x = input(); if (x > 0) v[0] = soma(x, 2); else v[0] = 0; while (x > 0) x = x - 1; output(v[0]); }
    NoAST* fnMain = no(NO_DECL_FUNC, "main", 7, TIPO_VOID);
    NoAST* blocoMain = no(NO_BLOCO, "bloco", 7);
    add(blocoMain, no(NO_DECL_VAR, "x", 8, TIPO_INT));
    NoAST* declV = no(NO_DECL_VAR, "v", 9, TIPO_INT);
    declV->ehVetor = true;
    declV->valorInt = 10;
    add(blocoMain, declV);

    // x = input();
    NoAST* atribIn = no(NO_ATRIB, "=", 10);
    add(atribIn, no(NO_VAR, "x", 10));
    add(atribIn, no(NO_CHAMADA, "input", 10));
    add(blocoMain, atribIn);

    // if (x > 0) v[0] = soma(x, 2); else v[0] = 0;
    NoAST* cmdIf = no(NO_IF, "if", 11);
    NoAST* condIf = no(NO_OP_BIN, ">", 11);
    add(condIf, no(NO_VAR, "x", 11));
    add(condIf, no(NO_NUM, "0", 11));
    add(cmdIf, condIf);

    NoAST* thenAtrib = no(NO_ATRIB, "=", 12);
    NoAST* v0a = no(NO_VAR, "v", 12);
    add(v0a, no(NO_NUM, "0", 12));
    NoAST* callSoma = no(NO_CHAMADA, "soma", 12);
    add(callSoma, no(NO_VAR, "x", 12));
    add(callSoma, no(NO_NUM, "2", 12));
    add(thenAtrib, v0a);
    add(thenAtrib, callSoma);
    add(cmdIf, thenAtrib);

    NoAST* elseAtrib = no(NO_ATRIB, "=", 13);
    NoAST* v0b = no(NO_VAR, "v", 13);
    add(v0b, no(NO_NUM, "0", 13));
    add(elseAtrib, v0b);
    add(elseAtrib, no(NO_NUM, "0", 13));
    add(cmdIf, elseAtrib);
    add(blocoMain, cmdIf);

    // while (x > 0) x = x - 1;
    NoAST* cmdWhile = no(NO_WHILE, "while", 14);
    NoAST* condW = no(NO_OP_BIN, ">", 14);
    add(condW, no(NO_VAR, "x", 14));
    add(condW, no(NO_NUM, "0", 14));
    add(cmdWhile, condW);
    NoAST* decX = no(NO_ATRIB, "=", 14);
    add(decX, no(NO_VAR, "x", 14));
    NoAST* subX = no(NO_OP_BIN, "-", 14);
    add(subX, no(NO_VAR, "x", 14));
    add(subX, no(NO_NUM, "1", 14));
    add(decX, subX);
    add(cmdWhile, decX);
    add(blocoMain, cmdWhile);

    // output(v[0]);
    NoAST* callOut = no(NO_CHAMADA, "output", 15);
    NoAST* v0c = no(NO_VAR, "v", 15);
    add(v0c, no(NO_NUM, "0", 15));
    add(callOut, v0c);
    add(blocoMain, callOut);

    add(fnMain, blocoMain);
    add(prog, fnMain);

    TabelaSimbolos tab;
    AnalisadorSemantico sem;
    bool ok = sem.analisar(prog, tab);
    assert(ok == true);
    assert(sem.getTotalErros() == 0);

    tab.imprimir();

    GeradorTAC tac;
    tac.gerar(prog, &tab);
    tac.imprimir();

    liberar(prog);
}

// Teste 2: Programa com varios erros semanticos
static void testarErrosSemanticos() {
    std::cout << "\n>>> TESTE 2: Erros Semanticos Esperados <<<\n";

    NoAST* prog = no(NO_PROGRAMA, "program", 1);
    NoAST* fnFoo = no(NO_DECL_FUNC, "foo", 1, TIPO_VOID);
    NoAST* bloco = no(NO_BLOCO, "bloco", 1);

    // 1) int x; int x; (duplicata)
    add(bloco, no(NO_DECL_VAR, "x", 2, TIPO_INT));
    add(bloco, no(NO_DECL_VAR, "x", 3, TIPO_INT));

    // 2) void k; (variavel void)
    add(bloco, no(NO_DECL_VAR, "k", 4, TIPO_VOID));

    // 3) y = x + 1; (y nao declarada)
    NoAST* a1 = no(NO_ATRIB, "=", 5);
    add(a1, no(NO_VAR, "y", 5));
    NoAST* s1 = no(NO_OP_BIN, "+", 5);
    add(s1, no(NO_VAR, "x", 5));
    add(s1, no(NO_NUM, "1", 5));
    add(a1, s1);
    add(bloco, a1);

    // 4) x = output(1); (incompatibilidade de tipo int = void)
    NoAST* a2 = no(NO_ATRIB, "=", 6);
    add(a2, no(NO_VAR, "x", 6));
    NoAST* cOut = no(NO_CHAMADA, "output", 6);
    add(cOut, no(NO_NUM, "1", 6));
    add(a2, cOut);
    add(bloco, a2);

    // 5) input(5); (numero errado de argumentos)
    NoAST* cIn = no(NO_CHAMADA, "input", 7);
    add(cIn, no(NO_NUM, "5", 7));
    add(bloco, cIn);

    add(fnFoo, bloco);
    add(prog, fnFoo);
    // 6) Ausencia de main()

    TabelaSimbolos tab;
    AnalisadorSemantico sem;
    bool ok = sem.analisar(prog, tab);
    assert(ok == false);
    assert(sem.getTotalErros() == 6);

    std::cout << "Total de erros semanticos detectados corretamente: " << sem.getTotalErros() << "\n";
    liberar(prog);
}

int main() {
    testarProgramaValido();
    testarErrosSemanticos();
    std::cout << "\nTodos os testes da Trilha B (SymTab + Semantico + TAC) passaram!\n";
    return 0;
}
