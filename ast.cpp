// ast.cpp - Construcao, liberacao e impressao da Arvore Sintatica Abstrata (Pessoa A)
#include "ast.h"
#include <iostream>
#include <fstream>
#include <sstream>

NoAST* criarNo(TipoNo tipo, const std::string& lexema, int linha, TipoDado tipoDado) {
    NoAST* no = new NoAST();
    no->tipoNo = tipo;
    no->lexema = lexema;
    no->linha = linha;
    no->tipoDado = tipoDado;
    return no;
}

// Filhos NULL (ex.: comando vazio ';' ou trecho descartado na recuperacao de erro) sao ignorados
void adicionarFilho(NoAST* pai, NoAST* filho) {
    if (pai && filho) {
        pai->filhos.push_back(filho);
    }
}

void liberarAST(NoAST* raiz) {
    if (!raiz) return;
    for (size_t i = 0; i < raiz->filhos.size(); ++i) {
        liberarAST(raiz->filhos[i]);
    }
    delete raiz;
}

std::string tipoDadoParaStr(TipoDado t) {
    switch (t) {
        case TIPO_INT:  return "int";
        case TIPO_VOID: return "void";
        default:        return "indefinido";
    }
}

std::string tipoNoParaStr(TipoNo t) {
    switch (t) {
        case NO_PROGRAMA:  return "Programa";
        case NO_DECL_VAR:  return "DeclVar";
        case NO_DECL_FUNC: return "DeclFunc";
        case NO_PARAM:     return "Param";
        case NO_BLOCO:     return "Bloco";
        case NO_IF:        return "If";
        case NO_WHILE:     return "While";
        case NO_RETURN:    return "Return";
        case NO_ATRIB:     return "Atrib";
        case NO_OP_BIN:    return "OpBin";
        case NO_VAR:       return "Var";
        case NO_CHAMADA:   return "Chamada";
        case NO_NUM:       return "Num";
    }
    return "?";
}

// Texto curto que descreve um no (usado tanto na saida textual quanto no .dot)
static std::string descreverNo(const NoAST* no) {
    std::ostringstream oss;
    oss << tipoNoParaStr(no->tipoNo);

    switch (no->tipoNo) {
        case NO_DECL_VAR:
        case NO_PARAM:
            oss << ": " << tipoDadoParaStr(no->tipoDado) << " " << no->lexema;
            if (no->ehVetor) {
                if (no->tipoNo == NO_DECL_VAR) oss << "[" << no->valorInt << "]";
                else oss << "[]";
            }
            break;
        case NO_DECL_FUNC:
            oss << ": " << tipoDadoParaStr(no->tipoDado) << " " << no->lexema << "()";
            break;
        case NO_OP_BIN:
        case NO_VAR:
        case NO_CHAMADA:
        case NO_NUM:
            oss << ": " << no->lexema;
            break;
        default:
            break;
    }
    return oss.str();
}

void imprimirASTTexto(const NoAST* raiz, int nivel) {
    if (!raiz) return;
    for (int i = 0; i < nivel; ++i) std::cout << "  ";
    std::cout << descreverNo(raiz) << "  (linha " << raiz->linha << ")\n";
    for (size_t i = 0; i < raiz->filhos.size(); ++i) {
        imprimirASTTexto(raiz->filhos[i], nivel + 1);
    }
}

// Escreve recursivamente nos e arestas no formato DOT; retorna o id do no gerado
static int escreverDot(const NoAST* no, std::ofstream& out, int& proximoId) {
    int id = proximoId++;
    std::string rotulo = descreverNo(no);

    // Escapa aspas para nao quebrar o arquivo .dot
    std::string escapado;
    for (size_t i = 0; i < rotulo.size(); ++i) {
        if (rotulo[i] == '"') escapado += "\\\"";
        else escapado += rotulo[i];
    }
    out << "  n" << id << " [label=\"" << escapado << "\"];\n";

    for (size_t i = 0; i < no->filhos.size(); ++i) {
        if (!no->filhos[i]) continue;
        int idFilho = escreverDot(no->filhos[i], out, proximoId);
        out << "  n" << id << " -> n" << idFilho << ";\n";
    }
    return id;
}

void gerarASTDot(const NoAST* raiz, const std::string& caminhoArquivo) {
    std::ofstream out(caminhoArquivo.c_str());
    if (!out) {
        std::cerr << "Nao foi possivel criar o arquivo " << caminhoArquivo << "\n";
        return;
    }
    out << "digraph AST {\n";
    out << "  node [shape=box, fontname=\"Courier\"];\n";
    if (raiz) {
        int proximoId = 0;
        escreverDot(raiz, out, proximoId);
    }
    out << "}\n";
}
