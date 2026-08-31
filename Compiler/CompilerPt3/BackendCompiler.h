#ifndef BACKENDCOMPILER_H
#define BACKENDCOMPILER_H

#include <iostream>
#include <fstream>
#include <vector>
#include <map>
#include <string>
#include <stack>

using namespace std;

class Expr;
class Stmt;

inline int pc = 0;
inline map<string, string> symbolvalues;
inline map<string, string> symboltable;
inline vector<Stmt *> insttable;
inline map<string, int> precMap;
inline vector<string> tokens;
inline vector<string> lexemes;
inline vector<string>::iterator tokitr;
inline vector<string>::iterator lexitr;

bool evalCondition(Expr*);

//helper function
inline bool isGlobalNum(const string& s) {
    if (s.empty()) return false;
    for (char c : s) {
        if (!isdigit(c)) return false;
    }
    return true;
}


class Expr {
public:
    virtual string toString() = 0;
    virtual ~Expr() {}
};

class StringExpr : public Expr { public: virtual string eval() = 0; };
class IntExpr : public Expr { public: virtual int eval() = 0; };

class StringConstExpr : public StringExpr {
private: string value;
public:
    StringConstExpr(string val) { value = val; }
    string eval() { return value; }
    string toString() { return "StringConstExpr: " + value; }
};

class StringIDExpr : public StringExpr {
private: string id;
public:
    StringIDExpr(string val) { id = val; }
    string eval() { return symbolvalues[id]; }
    string toString() { return "StringIDExpr id: " + id; }
};

class StringPostFixExpr : public Expr {
private:
    vector<string> expr;
    vector<string> exprtoks;
public:
    StringPostFixExpr() {}
    void populate_vectorString(string x, string t) { expr.push_back(x); exprtoks.push_back(t); }
    bool op(string term) { return (term == "+" || term == "==" || term == "!=" || term == "<" || term == ">" || term == "<=" || term == ">=" || term == "and" || term == "or"); }
    string true_or_false(bool v) { return v ? "true" : "false"; }
    string and_or_logic(const string& a, const string& b, string op) {
        bool A = (a == "true"); bool B = (b == "true");
        if (op == "and") return true_or_false(A && B);
        if (op == "or") return true_or_false(A || B);
        return "false";
    }
    string compare(string& a, string& b, string op) {
        if (op == "==") return true_or_false(a == b);
        if (op == "!=") return true_or_false(a != b);
        if (op == "<") return true_or_false(a < b);
        if (op == ">") return true_or_false(a > b);
        if (op == "<=") return true_or_false(a <= b);
        if (op == ">=") return true_or_false(a >= b);
        return "false";
    }
    string* compute_oper(string* a, string* b, string oper) {
        string A = *a; string B = *b;
        if (oper == "+") return new string(A + B);
        if (oper == "==" || oper == "!=" || oper == "<" || oper == ">" || oper == "<=" || oper == ">=") return new string(compare(A, B, oper));
        if (oper == "and" || oper == "or") return new string(and_or_logic(A, B, oper));
        return new string("false");
    }
    string eval() {
        stack<string*> valueStk;
        for (size_t i = 0; i < expr.size(); i++) {
            if (op(expr[i])) {
                if (valueStk.size() < 2) return "false";
                string* b = valueStk.top(); valueStk.pop();
                string* a = valueStk.top(); valueStk.pop();
                valueStk.push(compute_oper(a, b, expr[i]));
            } else {
                if (exprtoks[i] == "t_id") valueStk.push(new string(symbolvalues[expr[i]]));
                else valueStk.push(new string(expr[i]));
            }
        }
        return valueStk.empty() ? "false" : *valueStk.top();
    }
    string toString() override {
        string out = "StringPostFix: ";
        for (const auto& s : expr) out += s + " ";
        return out;
    }
};

class IntConstExpr : public IntExpr {
private: int value;
public:
    IntConstExpr(int val) { value = val; }
    int eval() { return value; }
    string toString() { return "IntConstExpr value: " + to_string(value); }
};

class IntIDExpr : public IntExpr {
private: string id;
public:
    IntIDExpr(string val) { id = val; }
    int eval() { return stoi(symbolvalues[id]); }
    string toString() { return "IntIDExpr id: " + id; }
};

class IntPostFixExpr : public IntExpr {
private: vector<string> expr;
public:
    IntPostFixExpr() {}
    void populate_vectorInt(string x) { expr.push_back(x); }
    bool op(string term) { return (term == "+" || term == "-" || term == "/" || term == "*" || term == "%" || term == ">" || term == ">=" || term == "<" || term == "<=" || term == "==" || term == "!=" || term == "and" || term == "or"); }
    int compute_oper(int a, int b, string oper) {
        if (oper == "+") return a + b; if (oper == "-") return a - b; if (oper == "*") return a * b;
        if (oper == "/") return (b == 0) ? 0 : a / b; if (oper == "%") return (b == 0) ? 0 : a % b;
        if (oper == "<") return a < b; if (oper == ">") return a > b; if (oper == "==") return a == b;
        if (oper == "!=") return a != b; if (oper == "<=") return a <= b; if (oper == ">=") return a >= b;
        if (oper == "and") return (a && b); if (oper == "or") return (a || b);
        return 0;
    }
    int eval() {
        stack<int> valueStk;
        for (size_t i = 0; i < expr.size(); i++) {
            if (op(expr[i])) {
                if (valueStk.size() < 2) return 0;
                int b = valueStk.top(); valueStk.pop();
                int a = valueStk.top(); valueStk.pop();
                valueStk.push(compute_oper(a, b, expr[i]));
            } else {
                if (symboltable.contains(expr[i])) {
                    string val = symbolvalues[expr[i]];
                    valueStk.push(val.empty() ? 0 : stoi(val));
                } else {
                    if (isGlobalNum(expr[i])) {
                        valueStk.push(stoi(expr[i]));
                    } else {
                        valueStk.push(0);
                    }
                }
            }
        }
        return valueStk.empty() ? 0 : valueStk.top();
    }

    string toString() {
        string out = "IntPostFix: ";
        for (const auto& s : expr) out += s + " ";
        return out;
    }
};

class Stmt {
private: string name;
public:
    Stmt(const string &name) { this->name = name; }
    virtual ~Stmt() {}
    virtual string toString() = 0;
    virtual void execute() = 0;
};

class AssignStmt : public Stmt {
private: string var; Expr *p_expr;
public:
    AssignStmt(const string &id, Expr *p_expr) : Stmt("assign") { this->var = id; this->p_expr = p_expr; }
    ~AssignStmt() { delete p_expr; }
    string toString() { return this->var + " = " + p_expr->toString(); }
    void execute() {
        if (symboltable[var] == "t_integer") {
            if (auto *intExpr = dynamic_cast<IntExpr *>(p_expr)) {
                symbolvalues[var] = to_string(intExpr->eval());
            } else if (auto *strExpr = dynamic_cast<StringPostFixExpr *>(p_expr)) {
                try {
                    symbolvalues[var] = to_string(stoi(strExpr->eval()));
                } catch (...) {
                    symbolvalues[var] = "0";
                }
            }
        } else if (symboltable[var] == "t_string") {
            if (auto *strExpr = dynamic_cast<StringPostFixExpr *>(p_expr)) {
                symbolvalues[var] = strExpr->eval();
            } else if (auto *intExpr = dynamic_cast<IntExpr *>(p_expr)) {
                symbolvalues[var] = to_string(intExpr->eval());
            }
        }
        pc++;
    }

};

class InputStmt : public Stmt {
private: string var;
public:
    InputStmt(const string &id) : Stmt("input") { this->var = id; }
    string toString() { return "input(" + this->var + ")"; }
    void execute() {
        if (symboltable[var] == "t_integer") { int value; cin >> value; symbolvalues[var] = to_string(value); }
        else if (symboltable[var] == "t_string") { string value; cin >> value; symbolvalues[var] = value; }
        pc++;
    }
};

class StrOutStmt : public Stmt {
private: string value;
public:
    StrOutStmt(const string &value) : Stmt("strOutput") { this->value = value; }
    string toString() { return "strOutput(" + this->value + ")"; }
    void execute() {
        cout << value << endl;
        pc++;
    }
};

class IntOutStmt : public Stmt {
private: int value;
public:
    IntOutStmt(int value) : Stmt("intOutput") { this->value = value; }
    string toString() { return "intOutput(" + to_string(value) + ")"; }
    void execute() {
        cout << value << endl;
        pc++;
    }
};

class IDOutStmt : public Stmt {
private: string var;
public:
    IDOutStmt(const string &var) : Stmt("idOutput") { this->var = var; }
    string toString() { return "idOutput(" + var + ")"; }
    void execute() {
        cout << symbolvalues[var] << endl;
        pc++;
    }
};

class GoToStmt : public Stmt {
private: int target;
public:
    GoToStmt(const int target) : Stmt("goToStmt") { this->target = target; }
    void setTarget(int target) { this->target = target; }
    string toString() { return "goToTarget = " + to_string(target); }
    void execute() { pc = target; }
};

class IfStmt : public Stmt {
private: Expr *p_expr; int elsetarget;
public:
    IfStmt(Expr *p_expr, int elsetarget) : Stmt("ifStmt") { this->p_expr = p_expr; this->elsetarget = elsetarget; }
    ~IfStmt() { delete this->p_expr; }
    string toString() { return "ifStmt(" + this->p_expr->toString() + ") elseTarget = " + to_string(this->elsetarget); }
    void setElseTarget(int elsetarget) { this->elsetarget = elsetarget; }
    void execute() { if (evalCondition(p_expr)) pc++; else pc = elsetarget; }
};

class WhileStmt : public Stmt {
private: Expr *p_expr; int elsetarget;
public:
    WhileStmt(Expr *p_expr, int elsetarget) : Stmt("whileStmt") { this->p_expr = p_expr; this->elsetarget = elsetarget; }
    ~WhileStmt() { delete this->p_expr; }
    string toString() { return "whileStmt(" + this->p_expr->toString() + ") elseTarget = " + to_string(this->elsetarget); }
    void setElseTarget(int elsetarget) { this->elsetarget = elsetarget; }
    void execute() { if (evalCondition(p_expr)) pc++; else pc = elsetarget; }
};

inline bool evalCondition(Expr* expr) {
    if (auto* intCond = dynamic_cast<IntExpr*>(expr)) return intCond->eval() != 0;
    if (auto* strCond = dynamic_cast<StringExpr*>(expr)) return strCond->eval() != "false";
    return false;
}

class BackendCompiler {
private:
    void buildStmt() {
        if (tokitr == tokens.end()) return;
        if (*tokitr == "t_if") { buildIf(); return; }
        if (*tokitr == "t_while") { buildWhile(); return; }
        if (*tokitr == "t_input") { buildInput(); return; }
        if (*tokitr == "t_output") { buildOutput(); return; }
        if (*tokitr == "t_id") { buildAssign(); return; }
        tokitr++; lexitr++;
    }
    void buildIf() {
        int elseTargetTemp = 0; GoToStmt* gotostmt = new GoToStmt(0);
        tokitr++; lexitr++; tokitr++; lexitr++;
        Expr* expr = buildExpr(); IfStmt* ifstmt = new IfStmt(expr, 0); // Ensure Expr* is used here
        insttable.push_back(ifstmt); int ifTemp = insttable.size() - 1;
        tokitr++; lexitr++; tokitr++; lexitr++;
        while (tokitr != tokens.end() && *tokitr != "t_end" && *tokitr != "t_else") { buildStmt(); }
        if (tokitr != tokens.end() && *tokitr == "t_else") {
            insttable.push_back(gotostmt); int gotoTemp = insttable.size() - 1;
            elseTargetTemp = insttable.size(); tokitr++; lexitr++;
            while (tokitr != tokens.end() && *tokitr != "t_end") { buildStmt(); }
            dynamic_cast<GoToStmt*>(insttable[gotoTemp])->setTarget(insttable.size());
        } else { delete gotostmt; elseTargetTemp = insttable.size(); }
        tokitr++; lexitr++; tokitr++; lexitr++;
        dynamic_cast<IfStmt*>(insttable[ifTemp])->setElseTarget(elseTargetTemp);
    }

    void buildWhile() {
        int elseTargetTemp = 0; tokitr++; lexitr++; tokitr++; lexitr++;
        int whileTemp = insttable.size();
        Expr* expr = buildExpr();
        WhileStmt* whilestmt = new WhileStmt(expr, 0);
        insttable.push_back(whilestmt);
        GoToStmt* gotostmt = new GoToStmt(whileTemp);
        tokitr++; lexitr++; tokitr++; lexitr++;
        while (tokitr != tokens.end() && *tokitr != "t_end") { buildStmt(); }
        insttable.push_back(gotostmt); elseTargetTemp = insttable.size();
        dynamic_cast<WhileStmt*>(insttable[whileTemp])->setElseTarget(elseTargetTemp);
        tokitr++; lexitr++; tokitr++; lexitr++;
    }


    void buildAssign() {
        string varName = *lexitr;
        tokitr++;
        lexitr++;
        if (tokitr == tokens.end() || *tokitr != "s_assign") return;
        tokitr++;
        lexitr++;
        Expr* expr = buildExpr();
        insttable.push_back(new AssignStmt(varName, expr));
        if (tokitr != tokens.end() && *tokitr == "s_semi") {
            tokitr++;
            lexitr++;
        }
    }

    void buildInput() {
        tokitr++;
        lexitr++;
        tokitr++;
        lexitr++;
        insttable.push_back(new InputStmt(*lexitr));
        tokitr++;
        lexitr++;
        tokitr++;
        lexitr++;
    }

    void buildOutput() {
        tokitr++; lexitr++; tokitr++; lexitr++;
        if (*tokitr == "t_string" || *tokitr == "t_text") {
            insttable.push_back(new StrOutStmt(*lexitr));
        }
        else if (*tokitr == "t_integer" || *tokitr == "t_number") {
            insttable.push_back(new IntOutStmt(stoi(*lexitr)));
        }
        else if (*tokitr == "t_id") {
            insttable.push_back(new IDOutStmt(*lexitr));
        }
        tokitr++; lexitr++; tokitr++; lexitr++;
    }


    bool op(string term) {
        return (term == "+" || term == "-" || term == "/" || term == "*" || term == "%" || term == ">" || term == ">=" ||
                term == "<" || term == "<=" || term == "==" || term == "!=" || term == "and" || term == "or");
    }

    bool isNum(string s) {
        if (s.empty()) return false;
        for (char c: s) { if (!isdigit(c)) return false; }
        return true;
    }

    Expr* singleToken(vector<string>& expr, vector<string>& tok) {
        if (expr.size() != 1) return nullptr;
        string term = expr[0];
        string token = tok[0];
        if (token == "t_number") return new IntConstExpr(stoi(term));
        if (token == "t_text") return new StringConstExpr(term);
        if (token == "t_id" && symboltable.contains(term)) {
            if (symboltable[term] == "t_integer") return new IntIDExpr(term);
            else return new StringIDExpr(term);
        }
        return nullptr;
    }


    bool isIntExpr(vector<string>& expr) {
        for (const auto& term : expr) {
            if (op(term)) {
                if (term == "+" || term == "-" || term == "*" || term == "/" || term == "%" ||
                    term == ">" || term == "<" || term == ">=" || term == "<=" || term == "==" || term == "!=") {
                    continue;
                    }
            }

            if (symboltable.contains(term)) {
                if (symboltable[term] == "t_integer") {
                    continue;
                } else {
                    return false;
                }
            }
            if (!isGlobalNum(term)) {
                return false;
            }
        }
        return true;
    }




    // Add the * right here so it returns a pointer:
    Expr* buildExpr() {
        vector<string> expr, exprToks, postFix, postFixToks; populateVectorWithToks(expr, exprToks);
        Expr* single = singleToken(expr, exprToks); if (single != nullptr) return single;
        createPostFix(postFix, postFixToks, expr, exprToks, precMap);
        if (isIntExpr(expr)) {
            auto* exp = new IntPostFixExpr();
            for (const auto& p : postFix) exp->populate_vectorInt(p);
            return exp;
        } else {
            auto* exp = new StringPostFixExpr();
            for (size_t i = 0; i < postFix.size(); i++) exp->populate_vectorString(postFix[i], postFixToks[i]);
            return exp;
        }
    }

    void populateVectorWithToks(vector<string> &expr, vector<string> &exprToks) {
        while (tokitr != tokens.end() && *tokitr != "s_semi" && *tokitr != "s_rparen" && *tokitr != "t_then" && *tokitr != "t_loop") {
            expr.push_back(*lexitr); exprToks.push_back(*tokitr); tokitr++; lexitr++;
        }
    }

    void createPostFix(vector<string> &postFix, vector<string> &postFixToks, vector<string> &expr, vector<string> &exprToks, map<string, int> &pMap) {
        stack<string> operStk; stack<string> operTokStk;
        for (size_t i = 0; i < expr.size(); i++) {
            if (!op(expr[i])) { postFix.push_back(expr[i]); postFixToks.push_back(exprToks[i]); }
            else {
                while (!operStk.empty() && pMap[operStk.top()] >= pMap[expr[i]]) {
                    postFix.push_back(operStk.top()); postFixToks.push_back(operTokStk.top());
                    operStk.pop(); operTokStk.pop();
                }
                operStk.push(expr[i]); operTokStk.push(exprToks[i]);
            }
        }
        while (!operStk.empty()) { postFix.push_back(operStk.top()); postFixToks.push_back(operTokStk.top()); operStk.pop(); operTokStk.pop(); }
    }


public:
    BackendCompiler(const vector<string> &parsedToks, const vector<string> &parsedLexs, const map<string, string> &validatedSymbols) {
        precMap["*"] = 5;
        precMap["/"] = 5;
        precMap["%"] = 5;
        precMap["+"] = 4;
        precMap["-"] = 4;
        precMap[">"] = 3;
        precMap["<"] = 3;
        precMap[">="] = 3;
        precMap["<="] = 3;
        precMap["=="] = 3;
        precMap["!="] = 3;
        precMap["and"] = 2;
        precMap["or"] = 1;
        tokens = parsedToks;
        lexemes = parsedLexs;
        symboltable = validatedSymbols;
        for (auto &symbol: symboltable) { symbolvalues[symbol.first] = (symbol.second == "t_integer") ? "0" : ""; }
        tokitr = tokens.begin();
        lexitr = lexemes.begin();
    }

    void compile() {
        while (tokitr != tokens.end()) {
            if (*tokitr == "t_if" || *tokitr == "t_while" || *tokitr == "t_id" || *tokitr == "t_input" || *tokitr ==
                "t_output") { buildStmt(); } else {
                tokitr++;
                lexitr++;
            }
        }
    }

    void run() { while (pc < insttable.size()) { insttable[pc]->execute(); } }

    void dump() {
        cout << "\n--- Virtual Machine Instruction Dump ---" << endl;
        for (size_t i = 0; i < insttable.size(); i++) cout << i << ": " << insttable[i]->toString() << endl;
    }
};
#endif // BACKENDCOMPILER_H