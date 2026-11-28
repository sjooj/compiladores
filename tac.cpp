#include "tac.h"
#include <iostream>
#include <sstream>

static std::string intStr(int n) {
    std::ostringstream oss;
    oss << n;
    return oss.str();
}

static bool ehOpRelacional(const std::string& op) {
    return op == "==" || op == "!=" || op == "<" ||
           op == "<=" || op == ">"  || op == ">=";
}

GeradorTAC::GeradorTAC()
    : contTemp(0), contRotulo(0), tabela(NULL) {}

std::string GeradorTAC::novoTemp() {
    contTemp++;
    return "t" + intStr(contTemp);
}

std::string GeradorTAC::novoRotulo() {
    contRotulo++;
    return "_L" + intStr(contRotulo);
}

void GeradorTAC::emitir(const std::string& linha) {
    instrucoes.push_back(linha);
}

void GeradorTAC::gerar(const NoAST* raiz, const TabelaSimbolos* tab) {
    instrucoes.clear();
    contTemp = 0;
    contRotulo = 0;
    tabela = tab;

    if (!raiz) return;

    if (raiz->tipoNo == NO_PROGRAMA) {
        gerarPrograma(raiz);
    } else {
        gerarComando(raiz);
    }
}

void GeradorTAC::gerarPrograma(const NoAST* no) {
    for (size_t i = 0; i < no->filhos.size(); ++i) {
        const NoAST* decl = no->filhos[i];
        if (!decl) continue;
        if (decl->tipoNo == NO_DECL_FUNC) {
            gerarFuncao(decl);
        }
    }
}

void GeradorTAC::gerarFuncao(const NoAST* no) {
    emitir("L_" + no->lexema + ":");
    for (size_t i = 0; i < no->filhos.size(); ++i) {
        const NoAST* filho = no->filhos[i];
        if (filho && filho->tipoNo == NO_BLOCO) {
            gerarBloco(filho);
        }
    }
}

void GeradorTAC::gerarBloco(const NoAST* no) {
    for (size_t i = 0; i < no->filhos.size(); ++i) {
        const NoAST* item = no->filhos[i];
        if (!item || item->tipoNo == NO_DECL_VAR) continue;
        gerarComando(item);
    }
}

void GeradorTAC::gerarComando(const NoAST* no) {
    if (!no) return;

    switch (no->tipoNo) {
        case NO_BLOCO:
            gerarBloco(no);
            break;

        case NO_IF: {
            if (no->filhos.size() < 2) break;
            std::string cond = gerarExpr(no->filhos[0]);
            std::string rotElse = novoRotulo();

            emitir("ifFalse " + cond + " goto " + rotElse);
            gerarComando(no->filhos[1]);

            if (no->filhos.size() >= 3 && no->filhos[2] != NULL) {
                std::string rotFim = novoRotulo();
                emitir("goto " + rotFim);
                emitir(rotElse + ":");
                gerarComando(no->filhos[2]);
                emitir(rotFim + ":");
            } else {
                emitir(rotElse + ":");
            }
            break;
        }

        case NO_WHILE: {
            if (no->filhos.size() < 2) break;
            std::string rotInicio = novoRotulo();
            std::string rotFim = novoRotulo();

            emitir(rotInicio + ":");
            std::string cond = gerarExpr(no->filhos[0]);
            emitir("ifFalse " + cond + " goto " + rotFim);
            gerarComando(no->filhos[1]);
            emitir("goto " + rotInicio);
            emitir(rotFim + ":");
            break;
        }

        case NO_RETURN:
            if (no->filhos.empty()) {
                emitir("return");
            } else {
                std::string val = gerarExpr(no->filhos[0]);
                emitir("return " + val);
            }
            break;

        default:
            // Atribuicao, chamada de funcao (ex: output(x)) ou expressao solta
            gerarExpr(no);
            break;
    }
}

std::string GeradorTAC::gerarExpr(const NoAST* no) {
    if (!no) return "";

    switch (no->tipoNo) {
        case NO_NUM:
            return no->lexema.empty() ? intStr(no->valorInt) : no->lexema;

        case NO_VAR:
            if (no->filhos.empty()) {
                return no->lexema;
            } else {
                // Acesso indexado (padrao do material de apoio: deslocamento em bytes = i * 4)
                std::string idx = gerarExpr(no->filhos[0]);
                std::string tDesl = novoTemp();
                emitir(tDesl + " = " + idx + " * 4");
                std::string tVal = novoTemp();
                emitir(tVal + " = " + no->lexema + "[" + tDesl + "]");
                return tVal;
            }

        case NO_ATRIB: {
            if (no->filhos.size() < 2) return "";
            const NoAST* lhs = no->filhos[0];
            std::string rhs = gerarExpr(no->filhos[1]);

            if (lhs && !lhs->filhos.empty()) {
                // Escrita em vetor: v[i] = rhs
                std::string idx = gerarExpr(lhs->filhos[0]);
                std::string tDesl = novoTemp();
                emitir(tDesl + " = " + idx + " * 4");
                emitir(lhs->lexema + "[" + tDesl + "] = " + rhs);
                return lhs->lexema + "[" + tDesl + "]";
            } else if (lhs) {
                emitir(lhs->lexema + " = " + rhs);
                return lhs->lexema;
            }
            return rhs;
        }

        case NO_OP_BIN: {
            if (no->filhos.size() < 2) return "";
            std::string esq = gerarExpr(no->filhos[0]);
            std::string dir = gerarExpr(no->filhos[1]);
            std::string t = novoTemp();

            if (ehOpRelacional(no->lexema)) {
                emitir(t + " = (" + esq + " " + no->lexema + " " + dir + ")");
            } else {
                emitir(t + " = " + esq + " " + no->lexema + " " + dir);
            }
            return t;
        }

        case NO_CHAMADA: {
            // Caso especial: output(expr) -> "output t" (conforme enunciado)
            if (no->lexema == "output" && no->filhos.size() == 1) {
                std::string arg = gerarExpr(no->filhos[0]);
                emitir("output " + arg);
                return "";
            }

            // Avalia argumentos antes de emitir 'param' (suporta chamadas encadeadas)
            std::vector<std::string> args;
            for (size_t i = 0; i < no->filhos.size(); ++i) {
                args.push_back(gerarExpr(no->filhos[i]));
            }
            for (size_t i = 0; i < args.size(); ++i) {
                emitir("param " + args[i]);
            }

            // Verifica se a funcao retorna void (se tabela disponivel)
            bool ehVoid = false;
            if (tabela) {
                const Simbolo* fn = tabela->buscar(no->lexema, "global");
                if (fn && fn->tipo == TIPO_VOID) {
                    ehVoid = true;
                }
            }

            std::string chamada = "call " + no->lexema + ", " + intStr((int)args.size());
            if (ehVoid) {
                emitir(chamada);
                return "";
            } else {
                std::string t = novoTemp();
                emitir(t + " = " + chamada);
                return t;
            }
        }

        default:
            return "";
    }
}

void GeradorTAC::imprimir() const {
    std::cout << "=========== CODIGO INTERMEDIARIO (TAC) ============\n";
    for (size_t i = 0; i < instrucoes.size(); ++i) {
        std::cout << instrucoes[i] << "\n";
    }
    std::cout << "===================================================\n";
}

const std::vector<std::string>& GeradorTAC::listar() const {
    return instrucoes;
}
