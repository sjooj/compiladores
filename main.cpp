// main.cpp - Ponto de entrada do compilador C- (Pessoa A)
// Encadeia: Scanner -> Parser/AST -> Analisador Semantico (+ Tabela de Simbolos) -> TAC
#include <cstdio>
#include <iostream>
#include <string>
#include "ast.h"
#include "symtab.h"
#include "semantic.h"
#include "tac.h"

// Definidos em scanner.l / parser.y
extern FILE* yyin;
extern NoAST* raizAST;
extern int totalErrosSintaticos;
int yyparse();
void imprimirTokens();

static void imprimirUso(const char* prog) {
    std::cerr << "Uso: " << prog << " <arquivo.cm> [arquivo_saida.dot]\n"
              << "     (sem argumentos, le o arquivo input.txt da pasta atual)\n";
}

int main(int argc, char* argv[]) {
    // Sem argumento: usa input.txt como entrada padrao
    std::string caminhoFonte = (argc >= 2) ? argv[1] : "input.txt";
    std::string caminhoDot = (argc >= 3) ? argv[2] : "ast.dot";

    yyin = fopen(caminhoFonte.c_str(), "r");
    if (!yyin) {
        std::cerr << "Nao foi possivel abrir o arquivo " << caminhoFonte << "\n";
        imprimirUso(argv[0]);
        return 1;
    }
    std::cout << "Compilando: " << caminhoFonte << "\n";

    // 1) Analise lexica + sintatica (erro lexico encerra o programa dentro do scanner)
    yyparse();
    fclose(yyin);

    imprimirTokens();

    if (totalErrosSintaticos > 0 || !raizAST) {
        std::cerr << "\nCompilacao interrompida: " << totalErrosSintaticos
                  << " erro(s) sintatico(s).\n";
        liberarAST(raizAST);
        return 1;
    }

    // 2) Analise semantica (popula a Tabela de Simbolos)
    TabelaSimbolos tabela;
    AnalisadorSemantico semantico;
    bool semanticoOk = semantico.analisar(raizAST, tabela);

    // 3) Saidas obrigatorias: Tabela de Simbolos, AST (texto + .dot) e TAC
    tabela.imprimir();

    std::cout << "\n========== ARVORE SINTATICA ABSTRATA ==========\n";
    imprimirASTTexto(raizAST);
    gerarASTDot(raizAST, caminhoDot);
    std::cout << "(AST tambem gravada em " << caminhoDot << ")\n";

    if (!semanticoOk) {
        std::cerr << "\nCompilacao interrompida: " << semantico.getTotalErros()
                  << " erro(s) semantico(s). Codigo intermediario nao gerado.\n";
        liberarAST(raizAST);
        return 1;
    }

    GeradorTAC tac;
    tac.gerar(raizAST, &tabela);
    tac.imprimir();

    liberarAST(raizAST);
    return 0;
}
