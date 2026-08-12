#ifndef SYNTAXANALYZER_H
#define SYNTAXANALYZER_H

#include <iostream>
#include <string>
#include <vector>
#include <map>

using namespace std;

class SyntaxAnalyzer {
private:
    vector<string> lexemes;
    vector<string> tokens;
    vector<string>::iterator lexitr;
    vector<string>::iterator tokitr;
    map<string, string> symboltable;

    bool vdec();
    int stmtlist();
    bool ifstmt();
    bool elsepart();
    bool assignstmt();
    bool outputstmt();
    bool logexpr();
    bool numterm();
    bool logicop();

    int vars();
    int stmt();
    bool whilestmt();
    bool inputstmt();
    bool simpleexpr();
    bool arithexpr();
    bool arithop();
    bool relop();
    bool strterm();
    bool relexpr();
    bool arithmexpr();

public:
    SyntaxAnalyzer(istream& infile);
    bool parse();


    const map<string, string>& getSymbolTable() const { return symboltable; }
    const vector<string>& getTokens() const { return tokens; }
    const vector<string>& getLexemes() const { return lexemes; }
};

#endif // SYNTAXANALYZER_H
