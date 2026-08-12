#include <iostream>
#include <fstream>
#include "CompilerPt1/LexAnalyzer.h"
#include "CompilerPt2/SyntaxAnalyzer.h"
#include "CompilerPt3/BackendCompiler.h"

using namespace std;

int main() {
    // ---- PHASE 1: LEXICAL ANALYSIS ----
    {
        ifstream lexemes("lexemes.txt");
        ifstream source("source.txt");
        ofstream sourcelexemes("sourcelexemes.txt");

        if (!lexemes || !source) {
            cout << "Error opening Phase 1 files." << endl;
            return 1;
        }

        LexAnalyzer lexanalyzer(lexemes);
        lexanalyzer.scanFile(source, sourcelexemes);
    }

    // ---- PHASE 2: SYNTAX ANALYSIS ----
    ifstream parsedTokens("sourcelexemes.txt");
    if (!parsedTokens) {
        cout << "Error opening intermediate token file." << endl;
        return 1;
    }

    SyntaxAnalyzer syntaxAnalyzer(parsedTokens);
    if (!syntaxAnalyzer.parse()) {
        cout << "\n>>> Compilation halted due to syntax errors." << endl;
        return 1;
    }
    cout << "\n>>> Parsing successful!" << endl;

    // ---- PHASE 3: Semantical Analysis ----
    BackendCompiler vmBackend(
        syntaxAnalyzer.getTokens(),
        syntaxAnalyzer.getLexemes(),
        syntaxAnalyzer.getSymbolTable()
    );

    vmBackend.compile();

    vmBackend.dump();

    cout << "\n--- Execution Output ---" << endl;
    vmBackend.run();
    cout << "\n------------------------" << endl;

    return 0;
}