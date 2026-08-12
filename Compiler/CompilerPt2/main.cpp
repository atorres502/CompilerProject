//Names: Alejandro Torres and Joseph Barron
#include <iostream>
#include <fstream>
#include <string>
#include <map>
#include <vector>
using namespace std;

class SyntaxAnalyzer {
private:
    vector<string> lexemes;
    vector<string> tokens;
    vector<string>::iterator lexitr;
    vector<string>::iterator tokitr;
    map<string, string> symboltable;

    //Alex's
    bool vdec();
    int stmtlist();
    bool ifstmt();
    bool elsepart();
    bool assignstmt();
    bool outputstmt();
    bool logexpr();
    bool numterm();
    bool logicop();

    //Joe's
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
    SyntaxAnalyzer(istream& infile) {
        string tok, lex, str;

        while(getline(infile, str)){
            size_t spacePos = str.find(' ');
            if (spacePos != string::npos) {
                tok = str.substr(0, spacePos);
                lex = str.substr(spacePos + 1);

                tokens.push_back(tok);
                lexemes.push_back(lex);
            }
        }

        tokitr = tokens.begin();
        lexitr = lexemes.begin();
    }

    bool parse() {
        if (vdec()) {
            if (tokitr != tokens.end() && *tokitr != "t_main") {
                cout << "expected main declaration" << endl;
                return false;
            }
            tokitr++; lexitr++;
            if (stmtlist() == 0) {
                return false;
            }
            if (tokitr != tokens.end() && *tokitr == "t_end") {
                return true;
            }
        }
        cout << "expected end declaration" << endl;
        return false;
    }
};


//Alex's Functions
bool SyntaxAnalyzer::vdec() {
    if (tokitr != tokens.end() && *tokitr == "t_main") {
        return true;
    }
    if (tokitr != tokens.end() && *tokitr == "t_var") {
        tokitr++; lexitr++;
        if (vars() > 0) {
            while (vars() > 0) {}
            return true;
        }
    }
    cout << "invalid variable declarations: " + *lexitr << endl;
    return false;
}

int SyntaxAnalyzer::stmtlist() {
    int result = stmt();
    while (result == 1) {
        result = stmt();
    }
    if (result == -1) return 0;
    return 1;
}

bool SyntaxAnalyzer::ifstmt() {
    if (tokitr == tokens.end() || *tokitr != "t_if") {
        return false;
    }
    tokitr++; lexitr++;
    if (tokitr != tokens.end() && *tokitr == "s_lparen") {
        tokitr++; lexitr++;
        if (logexpr()) {
            if (tokitr != tokens.end() && *tokitr == "s_rparen") {
                tokitr++; lexitr++;
                if (tokitr != tokens.end() && *tokitr == "t_then") {
                    tokitr++; lexitr++;
                    if (stmtlist() == 1) {
                        if (elsepart()) {
                            return true;
                        }
                    }
                }
            }
        }
    }
    cout << "invalid if statement: " + *lexitr << endl;
    return false;
}

bool SyntaxAnalyzer::elsepart() {
    if (tokitr != tokens.end() && *tokitr == "t_else") {
        tokitr++; lexitr++;
        if (stmtlist() == 1) {
            if (tokitr != tokens.end() && *tokitr == "t_end") {
                tokitr++; lexitr++;
                if (tokitr != tokens.end() && *tokitr == "t_if") {
                    tokitr++; lexitr++;
                    return true;
                }
            }
        }
    }
    if (tokitr != tokens.end() && *tokitr == "t_end") {
        tokitr++; lexitr++;
        if (tokitr != tokens.end() && *tokitr == "t_if") {
            tokitr++; lexitr++;
            return true;
        }
    }
    cout << "invalid else statement: " + *lexitr << endl;
    return false;
}

bool SyntaxAnalyzer::assignstmt() {
    if (tokitr == tokens.end() || *tokitr != "t_id") {
        return false;
    }

    string varName = *lexitr;

    if (!symboltable.contains(varName)) {
        cout << "undeclared variable: " + varName << endl;
        return false;
    }

    string varType = symboltable[varName];

    tokitr++; lexitr++;

    if (tokitr == tokens.end() || *tokitr != "s_assign") {
        tokitr--; lexitr--;
        return false;
    }

    tokitr++; lexitr++;

    bool expr = false;
    if (varType == "t_integer") {
        expr = arithmexpr();
        if (!expr) {
            cout << "invalid numeric assignment: " + varName << endl;
            return false;
        }
    } else if (varType == "t_string") {
        expr = strterm();
        if (!expr) {
            cout << "invalid string assignment: " + varName << endl;
            return false;
        }
    } else {
        return false;
    }

    if (tokitr != tokens.end() && *tokitr == "s_semi") {
        tokitr++; lexitr++;
        return true;
    }
    cout << "expected ';' after assignment to: " + varName << endl;
    return false;
}

bool SyntaxAnalyzer::outputstmt() {
    if (tokitr != tokens.end() && *tokitr == "t_output") {
        tokitr++; lexitr++;
        if (tokitr != tokens.end() && *tokitr == "s_lparen") {
            tokitr++; lexitr++;
            if (numterm() || strterm()) {
                if (tokitr != tokens.end() && *tokitr == "s_rparen") {
                    tokitr++; lexitr++;
                    return true;
                }
            }
        }
    }
    cout << "invalid output statement: " + *lexitr << endl;
    return false;
}

bool SyntaxAnalyzer::logexpr() {
    if (relexpr()) {
        while (logicop()) {
            if (!relexpr()) {
                cout << "expected expression after logical operator: " + *lexitr << endl;
                return false;
            }
        }
        return true;
    }
    cout << "invalid logical expression statement: " + *lexitr << endl;
    return false;
}

bool SyntaxAnalyzer::numterm() {
    if (tokitr != tokens.end()) {
        if (*tokitr == "t_number") {
            tokitr++; lexitr++;
            return true;
        }
        if (*tokitr == "t_id" && symboltable.contains(*lexitr) &&
            symboltable[*lexitr] == "t_integer") {
            tokitr++; lexitr++;
            return true;
        }
        if (*tokitr == "t_id" && !symboltable.contains(*lexitr)) {
            cout << "undeclared variable: " + *lexitr << endl;
        }
    }
    return false;
}

bool SyntaxAnalyzer::logicop() {
    if (tokitr != tokens.end() && (*tokitr == "t_and" || *tokitr == "t_or")) {
        tokitr++; lexitr++;
        return true;
    }
    return false;
}


//Joe's Functions
int SyntaxAnalyzer::vars() {
    bool isComma = true;
    string type = "";
    if (tokitr != tokens.end() && (*tokitr == "t_integer" || *tokitr == "t_string")) {
        type = *tokitr;
        tokitr++; lexitr++;
        while (tokitr != tokens.end() && isComma) {
            if (*tokitr == "t_id") {
                if (symboltable.contains(*lexitr)) {
                    return 0;
                }
                symboltable[*lexitr] = type;
                tokitr++; lexitr++;
            }
            else {
                return 0;
            }
            if (tokitr != tokens.end() && *tokitr == "s_comma") {
                tokitr++; lexitr++;
            }
            else {
                isComma = false;
            }
        }
        if (tokitr != tokens.end() && *tokitr == "s_semi") {
            lexitr++; tokitr++;
            return 1;
        }
        return 0;
    }
    return 0;
}

int SyntaxAnalyzer::stmt() {
    if (tokitr != tokens.end() && *tokitr == "t_end") {
        auto nextTok = tokitr + 1;
        if (nextTok == tokens.end() || *nextTok == "t_loop" ||*nextTok == "t_if" || *nextTok == "t_main") {
            return 0;
        }
        cout << "end statement too early : " + *lexitr << endl;
        return -1;
    }
    if (ifstmt()) {
        return 1;
    }
    if (whilestmt()) {
        return 1;
    }
    if (assignstmt()) {
        return 1;
    }
    if (inputstmt()) {
        return 1;
    }
    if (outputstmt()) {
        return 1;
    }
    tokitr++; lexitr++;
    return 0;
}

bool SyntaxAnalyzer::whilestmt() {
    if (tokitr == tokens.end() || *tokitr != "t_while") {
        return false;
    }
    lexitr++; tokitr++;
    if (tokitr != tokens.end() && *tokitr != "s_lparen") {
        cout << "error in while loop: " + *lexitr << endl;
        return false;
    }
    lexitr++; tokitr++;
    if (!logexpr()) {
        cout << "error in while loop: " + *lexitr << endl;
        return false;
    }
    if (tokitr != tokens.end() && *tokitr != "s_rparen") {
        cout << "error in while loop: " + *lexitr << endl;
        return false;
    }
    lexitr++; tokitr++;
    if (tokitr != tokens.end() && *tokitr != "t_loop") {
        cout << "error in while loop: " + *lexitr << endl;
        return false;
    }
    lexitr++; tokitr++;
    if (!stmtlist()) {
        return false;
    }
    if (tokitr != tokens.end() && *tokitr != "t_end") {
        cout << "error in while loop: " + *lexitr << endl;
        return false;
    }
    lexitr++; tokitr++;
    if (tokitr != tokens.end() && *tokitr != "t_loop") {
        cout << "error in while loop: " + *lexitr << endl;
        return false;
    }
    lexitr++; tokitr++;
    return true;
}

bool SyntaxAnalyzer::inputstmt() {
    if (tokitr == tokens.end() || *tokitr != "t_input") {
        return false;
    }
    lexitr++; tokitr++;
    if (tokitr != tokens.end() && *tokitr != "s_lparen") {
        cout << "error in input statement: " + *lexitr << endl;
        return false;
    }
    lexitr++; tokitr++;
    if ((tokitr != tokens.end() && *tokitr != "t_id") || !symboltable.contains(*lexitr)) {
        cout << "invalid id or id not found: " + *lexitr << endl;
        return false;
    }
    lexitr++; tokitr++;
    if (tokitr != tokens.end() && *tokitr != "s_rparen") {
        cout << "error in input statement: " + *lexitr << endl;
        return false;
    }
    lexitr++; tokitr++;
    return true;
}

bool SyntaxAnalyzer::relop() {
    if (tokitr != tokens.end() && (*tokitr == "s_eq" || *tokitr == "s_gt" || *tokitr == "s_lt"
        || *tokitr == "s_ne" || *tokitr == "s_ge" || *tokitr == "s_le")) {
        lexitr++; tokitr++;
        return true;
    }
    cout << "invalid relational operator: " + *lexitr << endl;
    return false;
}

bool SyntaxAnalyzer::arithop() {
    if (tokitr != tokens.end() && (*tokitr == "s_plus" || *tokitr == "s_minus"
        || *tokitr == "s_mult" || *tokitr == "s_div" || *tokitr == "s_mod")) {
        lexitr++; tokitr++;
        return true;
    }
    return false;
}

bool SyntaxAnalyzer::arithmexpr() {
    if (!numterm()) {
        return false;
    }
    while (arithop()) {
        if (!numterm()) {
            return false;
        }
    }
    return true;
}

bool SyntaxAnalyzer::relexpr() {
    if (!arithmexpr()) {
        return false;
    }
    if (!relop()) {
        return false;
    }
    if (!arithmexpr()) {
        return false;
    }
    return true;
}

bool SyntaxAnalyzer::strterm() {
    if (tokitr != tokens.end() && *tokitr == "t_text") {
        lexitr++; tokitr++;
        return true;
    }
    if (tokitr != tokens.end() && *tokitr == "t_id") {
        if (symboltable.contains(*lexitr) && (symboltable[*lexitr] == "t_string")) {
            lexitr++; tokitr++;
            return true;
        }
        if (!symboltable.contains(*lexitr)) {
            cout << "undeclared variable: " + *lexitr << endl;
        }
    }
    cout << "invalid string term: " + *lexitr << endl;
    return false;
}

int main() {
    ifstream lexAnalyzedFile("test.txt");
    if (!lexAnalyzedFile.is_open()) {
        cout << "Error opening file" << endl;
        return 1;
    }

    SyntaxAnalyzer syntaxAnalyzer(lexAnalyzedFile);
    syntaxAnalyzer.parse() ? cout << "No errors were found." : cout << syntaxAnalyzer.parse() << endl;
    return 0;
}