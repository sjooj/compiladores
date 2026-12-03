#include "semantic.h"
#include <iostream>
#include <sstream>

static std::string intParaStr(int v) {
    std::ostringstream oss;
    oss << v;
    return oss.str();
}

AnalisadorSemantico::AnalisadorSemantico()
    : tabela(NULL),
      totalErros(0),
      contadorBlocos(0),
      tipoRetornoFuncAtual(TIPO_INDEFINIDO) {}

void AnalisadorSemantico::reportarErro(const std::string& id, int linha) {
    std::cerr << "ERRO SEMANTICO: identificador \"" << id << "\" - LINHA: " << linha << "\n";
    totalErros++;
}

int AnalisadorSemantico::getTotalErros() const {
    return totalErros;
}

bool AnalisadorSemantico::analisar(const NoAST* raiz, TabelaSimbolos& tab) {
    tabela = &tab;
    totalErros = 0;
    contadorBlocos = 0;
    tipoRetornoFuncAtual = TIPO_INDEFINIDO;
    nomeFuncAtual = "";

    if (!raiz) {
        return false;
    }

    if (raiz->tipoNo == NO_PROGRAMA) {
        analisarPrograma(raiz);
    } else {
        analisarComando(raiz, "global");
    }

    // Regra de C- (Louden): a ultima declaracao do programa deve ser "void main(void)"
    const NoAST* ultima = raiz->filhos.empty() ? NULL : raiz->filhos.back();
    int linhaFinal = ultima ? ultima->linha : raiz->linha;
    const Simbolo* mainSim = tabela->buscar("main", "global");
    if (!mainSim || mainSim->categoria != CAT_FUNC || !mainSim->params.empty() ||
        mainSim->tipo != TIPO_VOID) {
        reportarErro("main", mainSim ? mainSim->linha : linhaFinal);
    } else if (!ultima || ultima->tipoNo != NO_DECL_FUNC || ultima->lexema != "main") {
        reportarErro("main", mainSim->linha);
    }

    return totalErros == 0;
}

void AnalisadorSemantico::analisarPrograma(const NoAST* no) {
    for (size_t i = 0; i < no->filhos.size(); ++i) {
        const NoAST* decl = no->filhos[i];
        if (!decl) continue;

        if (decl->tipoNo == NO_DECL_VAR) {
            analisarDeclVar(decl, "global");
        } else if (decl->tipoNo == NO_DECL_FUNC) {
            analisarDeclFunc(decl);
        }
    }
}

void AnalisadorSemantico::analisarDeclVar(const NoAST* no, const std::string& escopo) {
    if (no->tipoDado == TIPO_VOID) {
        reportarErro(no->lexema, no->linha);
        return;
    }

    Simbolo s;
    s.nome = no->lexema;
    s.tipo = no->tipoDado;
    s.categoria = no->ehVetor ? CAT_VETOR : CAT_VAR;
    s.escopo = escopo;
    s.linha = no->linha;

    if (!tabela->inserir(s)) {
        reportarErro(no->lexema, no->linha);
    }
}

void AnalisadorSemantico::analisarDeclFunc(const NoAST* no) {
    Simbolo fn;
    fn.nome = no->lexema;
    fn.tipo = no->tipoDado;
    fn.categoria = CAT_FUNC;
    fn.escopo = "global";
    fn.linha = no->linha;

    // Coleta tipos dos parametros para assinatura da funcao
    for (size_t i = 0; i < no->filhos.size(); ++i) {
        const NoAST* filho = no->filhos[i];
        if (filho && filho->tipoNo == NO_PARAM) {
            fn.params.push_back(filho->tipoDado);
        }
    }

    if (!tabela->inserir(fn)) {
        reportarErro(no->lexema, no->linha);
    }

    // Entra no escopo da funcao
    std::string escopoFunc = no->lexema;
    tipoRetornoFuncAtual = no->tipoDado;
    nomeFuncAtual = no->lexema;

    // Insere parametros no escopo da funcao
    for (size_t i = 0; i < no->filhos.size(); ++i) {
        const NoAST* filho = no->filhos[i];
        if (!filho) continue;

        if (filho->tipoNo == NO_PARAM) {
            if (filho->tipoDado == TIPO_VOID) {
                reportarErro(filho->lexema, filho->linha);
                continue;
            }
            Simbolo p;
            p.nome = filho->lexema;
            p.tipo = filho->tipoDado;
            p.categoria = filho->ehVetor ? CAT_VETOR : CAT_VAR;
            p.escopo = escopoFunc;
            p.linha = filho->linha;

            if (!tabela->inserir(p)) {
                reportarErro(filho->lexema, filho->linha);
            }
        } else if (filho->tipoNo == NO_BLOCO) {
            // Bloco principal da funcao compartilha o escopo da funcao
            analisarBloco(filho, escopoFunc, false);
        }
    }

    tipoRetornoFuncAtual = TIPO_INDEFINIDO;
    nomeFuncAtual = "";
}

void AnalisadorSemantico::analisarBloco(const NoAST* no, const std::string& escopo, bool criarNovoEscopo) {
    std::string escopoBloco = escopo;
    if (criarNovoEscopo) {
        contadorBlocos++;
        escopoBloco = escopo + "/b" + intParaStr(contadorBlocos);
    }

    for (size_t i = 0; i < no->filhos.size(); ++i) {
        const NoAST* item = no->filhos[i];
        if (!item) continue;

        if (item->tipoNo == NO_DECL_VAR) {
            analisarDeclVar(item, escopoBloco);
        } else {
            analisarComando(item, escopoBloco);
        }
    }
}

void AnalisadorSemantico::analisarComando(const NoAST* no, const std::string& escopo) {
    if (!no) return;

    switch (no->tipoNo) {
        case NO_BLOCO:
            analisarBloco(no, escopo, true);
            break;

        case NO_IF:
            if (no->filhos.size() >= 1) {
                TipoDado tCond = analisarExpr(no->filhos[0], escopo);
                if (tCond == TIPO_VOID) {
                    reportarErro("if", no->linha);
                }
            }
            if (no->filhos.size() >= 2) {
                analisarComando(no->filhos[1], escopo);
            }
            if (no->filhos.size() >= 3) {
                analisarComando(no->filhos[2], escopo);
            }
            break;

        case NO_WHILE:
            if (no->filhos.size() >= 1) {
                TipoDado tCond = analisarExpr(no->filhos[0], escopo);
                if (tCond == TIPO_VOID) {
                    reportarErro("while", no->linha);
                }
            }
            if (no->filhos.size() >= 2) {
                analisarComando(no->filhos[1], escopo);
            }
            break;

        case NO_RETURN:
            if (tipoRetornoFuncAtual == TIPO_VOID) {
                if (!no->filhos.empty()) {
                    reportarErro(nomeFuncAtual, no->linha);
                }
            } else if (tipoRetornoFuncAtual == TIPO_INT) {
                if (no->filhos.empty()) {
                    reportarErro(nomeFuncAtual, no->linha);
                } else {
                    TipoDado tRet = analisarExpr(no->filhos[0], escopo);
                    if (tRet != TIPO_INT && tRet != TIPO_INDEFINIDO) {
                        reportarErro(nomeFuncAtual, no->linha);
                    }
                }
            }
            break;

        default:
            analisarExpr(no, escopo);
            break;
    }
}

TipoDado AnalisadorSemantico::analisarExpr(const NoAST* no, const std::string& escopo) {
    if (!no) return TIPO_INDEFINIDO;

    switch (no->tipoNo) {
        case NO_NUM:
            return TIPO_INT;

        case NO_VAR: {
            const Simbolo* s = tabela->buscar(no->lexema, escopo);
            if (!s) {
                reportarErro(no->lexema, no->linha);
                return TIPO_INDEFINIDO;
            }
            if (s->categoria == CAT_FUNC) {
                reportarErro(no->lexema, no->linha);
                return TIPO_INDEFINIDO;
            }
            if (!no->filhos.empty()) {
                // Acesso indexado v[expr]
                if (s->categoria != CAT_VETOR) {
                    reportarErro(no->lexema, no->linha);
                }
                TipoDado tIdx = analisarExpr(no->filhos[0], escopo);
                if (tIdx != TIPO_INT && tIdx != TIPO_INDEFINIDO) {
                    reportarErro(no->lexema, no->linha);
                }
            }
            return s->tipo;
        }

        case NO_ATRIB: {
            if (no->filhos.size() < 2) return TIPO_INDEFINIDO;
            const NoAST* lhs = no->filhos[0];
            const NoAST* rhs = no->filhos[1];

            TipoDado tLhs = analisarExpr(lhs, escopo);
            TipoDado tRhs = analisarExpr(rhs, escopo);

            // Em C-, nao se atribui a um vetor inteiro sem indice
            if (lhs && lhs->tipoNo == NO_VAR && lhs->filhos.empty()) {
                const Simbolo* s = tabela->buscar(lhs->lexema, escopo);
                if (s && s->categoria == CAT_VETOR) {
                    reportarErro(lhs->lexema, lhs->linha);
                }
            }

            if (tLhs != TIPO_INDEFINIDO && tRhs != TIPO_INDEFINIDO && tLhs != tRhs) {
                reportarErro(lhs ? lhs->lexema : "=", no->linha);
                return TIPO_INDEFINIDO;
            }
            return tLhs;
        }

        case NO_OP_BIN: {
            if (no->filhos.size() < 2) return TIPO_INDEFINIDO;
            TipoDado tEsq = analisarExpr(no->filhos[0], escopo);
            TipoDado tDir = analisarExpr(no->filhos[1], escopo);

            if ((tEsq != TIPO_INT && tEsq != TIPO_INDEFINIDO) ||
                (tDir != TIPO_INT && tDir != TIPO_INDEFINIDO)) {
                reportarErro(no->lexema, no->linha);
                return TIPO_INDEFINIDO;
            }
            return TIPO_INT;
        }

        case NO_CHAMADA: {
            const Simbolo* fn = tabela->buscar(no->lexema, escopo);
            if (!fn || fn->categoria != CAT_FUNC) {
                reportarErro(no->lexema, no->linha);
                // Ainda analisa argumentos para nao esconder outros erros
                for (size_t i = 0; i < no->filhos.size(); ++i) {
                    analisarExpr(no->filhos[i], escopo);
                }
                return TIPO_INDEFINIDO;
            }

            // Verifica quantidade de argumentos
            if (no->filhos.size() != fn->params.size()) {
                reportarErro(no->lexema, no->linha);
            }

            // Verifica tipo de cada argumento
            for (size_t i = 0; i < no->filhos.size(); ++i) {
                TipoDado tArg = analisarExpr(no->filhos[i], escopo);
                if (i < fn->params.size() && tArg != TIPO_INDEFINIDO && tArg != fn->params[i]) {
                    reportarErro(no->lexema, no->linha);
                }
            }

            return fn->tipo;
        }

        default:
            return TIPO_INDEFINIDO;
    }
}
