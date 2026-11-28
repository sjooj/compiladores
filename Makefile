CXX = g++
CXXFLAGS = -Wall -Wextra
FLEX = flex
BISON = bison

# Alvo principal (compilador completo apos integracao A + B)
TARGET = compilador.exe

all: $(TARGET)

parser.tab.c parser.tab.h: parser.y
	$(BISON) -d parser.y

lex.yy.c: scanner.l parser.tab.h
	$(FLEX) scanner.l

$(TARGET): lex.yy.c parser.tab.c ast.cpp symtab.cpp semantic.cpp tac.cpp main.cpp
	$(CXX) $(CXXFLAGS) -o $(TARGET) lex.yy.c parser.tab.c ast.cpp symtab.cpp semantic.cpp tac.cpp main.cpp

# Alvos auxiliares para a Pessoa B compilar e testar seus modulos de forma independente
test_symtab: symtab.cpp test_symtab.cpp
	$(CXX) $(CXXFLAGS) -o test_symtab.exe symtab.cpp test_symtab.cpp

test_backend: symtab.cpp semantic.cpp tac.cpp test_backend.cpp
	$(CXX) $(CXXFLAGS) -o test_backend.exe symtab.cpp semantic.cpp tac.cpp test_backend.cpp

clean:
	del /Q $(TARGET) test_symtab.exe test_backend.exe lex.yy.c parser.tab.c parser.tab.h ast.dot 2>NUL || true
