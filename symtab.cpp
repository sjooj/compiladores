#include "symtab.h"
#include <iostream>
#include <iomanip>

static std::string tipoParaTexto(TipoDado t) {
    if (t == TIPO_INT) return "int";
    if (t == TIPO_VOID) return "void";
    return "indefinido";
}

std::string categoriaParaStr(CategoriaSimbolo c) {
    if (c == CAT_VAR) return "var";
    if (c == CAT_VETOR) return "vetor";
    if (c == CAT_FUNC) return "func";
    return "?";
}

TabelaSimbolos::TabelaSimbolos() {
    // Funcoes pre-definidas da linguagem C-
    Simbolo fnInput;
    fnInput.nome = "input";
    fnInput.tipo = TIPO_INT;
    fnInput.categoria = CAT_FUNC;
    fnInput.escopo = "global";
    fnInput.linha = 0;
    simbolos.push_back(fnInput);

    Simbolo fnOutput;
    fnOutput.nome = "output";
    fnOutput.tipo = TIPO_VOID;
    fnOutput.categoria = CAT_FUNC;
    fnOutput.escopo = "global";
    fnOutput.linha = 0;
    fnOutput.params.push_back(TIPO_INT);
    simbolos.push_back(fnOutput);
}

bool TabelaSimbolos::existeNoEscopo(const std::string& nome, const std::string& escopo) const {
    for (size_t i = 0; i < simbolos.size(); ++i) {
        if (simbolos[i].nome == nome && simbolos[i].escopo == escopo) {
            return true;
        }
    }
    return false;
}

bool TabelaSimbolos::inserir(const Simbolo& s) {
    if (existeNoEscopo(s.nome, s.escopo)) {
        return false;
    }
    simbolos.push_back(s);
    return true;
}

const Simbolo* TabelaSimbolos::buscar(const std::string& nome, const std::string& escopoAtual) const {
    // Tenta do escopo mais interno para fora (ex: "main/b1" -> "main" -> "global")
    std::string escopo = escopoAtual;
    while (!escopo.empty()) {
        for (size_t i = 0; i < simbolos.size(); ++i) {
            if (simbolos[i].nome == nome && simbolos[i].escopo == escopo) {
                return &simbolos[i];
            }
        }
        size_t pos = escopo.rfind('/');
        if (pos == std::string::npos) {
            break;
        }
        escopo = escopo.substr(0, pos);
    }

    // Fallback para o escopo global
    if (escopoAtual != "global") {
        for (size_t i = 0; i < simbolos.size(); ++i) {
            if (simbolos[i].nome == nome && simbolos[i].escopo == "global") {
                return &simbolos[i];
            }
        }
    }

    return NULL;
}

void TabelaSimbolos::imprimir() const {
    std::cout << "================ TABELA DE SIMBOLOS ================\n";
    std::cout << std::left
              << std::setw(16) << "Nome"
              << std::setw(10) << "Tipo"
              << std::setw(10) << "Categoria"
              << std::setw(16) << "Escopo"
              << "Linha\n";
    std::cout << "----------------------------------------------------\n";

    for (size_t i = 0; i < simbolos.size(); ++i) {
        const Simbolo& s = simbolos[i];
        std::cout << std::left
                  << std::setw(16) << s.nome
                  << std::setw(10) << tipoParaTexto(s.tipo)
                  << std::setw(10) << categoriaParaStr(s.categoria)
                  << std::setw(16) << s.escopo
                  << s.linha << "\n";
    }
    std::cout << "====================================================\n";
}

const std::vector<Simbolo>& TabelaSimbolos::listar() const {
    return simbolos;
}
