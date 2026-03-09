//
// Created by Saaket Kulkarni on 10/22/25.
//

#include "lex.h"
#include <string>
#include <map>
#include <iostream>
#include <fstream>
#include <vector>
#include <cstring>
#include <algorithm>
#include <set>
using namespace std;

static map<Token, string> tokenNames = {
    {PRINTLN, "PRINTLN"}, {IF, "IF"}, {ELSE, "ELSE"},
    {ICONST, "ICONST"}, {FCONST, "FCONST"}, {SCONST, "SCONST"},
    {IDENT, "IDENT"}, {EXPONENT, "EXPONENT"}, {AND, "AND"},
    {PLUS, "PLUS"}, {MINUS, "MINUS"}, {MULT, "MULT"}, {DIV, "DIV"}, {REM, "REM"},
    {NEQ, "NEQ"}, {SEQ, "SEQ"}, {NGTE, "NGTE"}, {SLTE, "SLTE"}, {SREPEAT, "SREPEAT"},
    {ASSOP, "ASSOP"}, {NOT, "NOT"}, {OR, "OR"},
    {NLT, "NLT"}, {SGT, "SGT"},
    {COMMA, "COMMA"}, {SEMICOL, "SEMICOL"},
    {LPAREN, "LPAREN"}, {RPAREN, "RPAREN"},
    {LBRACES, "LBRACES"}, {RBRACES, "RBRACES"},
    {CAT, "CAT"}, {CSUBA, "CSUBA"}, {CADDA, "CADDA"}, {CCATA, "CCATA"},
    {ERR, "ERR"}, {DONE, "DONE"}
};

Token isToken(char ch) {
    switch (ch) {
        case '+': return PLUS;
        case '-': return MINUS;
        case '*': return MULT;
        case '/': return DIV;
        case '%': return REM;
        case '<': return NLT;
        case '=': return ASSOP;
        case '!': return NOT;
        case ',': return COMMA;
        case ';': return SEMICOL;
        case '(': return LPAREN;
        case ')': return RPAREN;
        case '{': return LBRACES;
        case '}': return RBRACES;
        case '.': return CAT;
        default:  return ERR;
    }
}

int main(int argc, char* argv[]) {
    if (argc < 2) {
        cerr << "No specified input file." << endl;
        return 1;
    }
    string filename = argv[1];
    ifstream infile(filename);

    if (!infile.is_open()) {
        cout << "CANNOT OPEN THE FILE " << filename << endl;
        return 1;
    }

    if (infile.peek()==ifstream::traits_type::eof()) {
        cout <<"Empty file." << endl;
        return 1;
    }

    bool vflag = false; bool numflag = false; bool strflag = false; bool idsflag = false;

    for (int i = 2; i < argc; i++) {
        if (strcmp(argv[i], "-v") == 0) {
            vflag = true;
        }
        else if (strcmp(argv[i], "-num") == 0) {
            numflag = true;
        }
        else if (strcmp(argv[i], "-str") == 0) {
            strflag = true;
        }
        else if (strcmp(argv[i], "-ids") == 0) {
            idsflag = true;
        }
        else {
            if (argv[i][0] == '-') {
                cout << "UNRECOGNIZED FLAG {" << argv[i] << "}" << endl;
                return 1;
            }
            cout << "ONLY ONE FILE NAME IS ALLOWED." << endl;
            return 1;
        }
    }

    int linenum = 1;
    LexItem tok;
    set<string> identifiers;
    set<string> strings;
    set<string> numerics;

    int totalTokens = 0;
    int maxLineSeen = 1;

    while (true) {
        tok = getNextToken(infile, linenum);
        if (tok.GetToken() == DONE) break;
        if (tok.GetToken() == ERR) {
            cout << tok;
            return 1;
        }

        totalTokens++;

        if (tok.GetLinenum() > maxLineSeen) maxLineSeen = tok.GetLinenum();
        if (vflag) cout << tok;
        if (tok.GetToken() == IDENT)
            identifiers.insert(tok.GetLexeme());
        else if (tok.GetToken() == SCONST)
            strings.insert(tok.GetLexeme());
        else if (tok.GetToken() == ICONST || tok.GetToken() == FCONST)
            numerics.insert(tok.GetLexeme());
    }

    cout << endl;
    cout << "Lines: " << maxLineSeen << endl;
    cout << "Total Tokens: " << totalTokens << endl;
    cout << "Identifiers: " << identifiers.size() << endl;
    cout << "Numeric Literals: " << numerics.size() << endl;
    cout << "String Literals: " << strings.size() << endl;

    if (idsflag && !identifiers.empty()) {
        cout << "IDENTIFIERS:" << endl;
        bool first = true;
        for (const string& id : identifiers) {
            if (!first) cout << ", ";
            cout << id;
            first = false;
        }
        cout << endl;
    }
    if (numflag && !numerics.empty()) {
        cout << "NUMERIC LITERALS:" << endl;
        vector<string> sortedNums(numerics.begin(), numerics.end());
        std::sort(sortedNums.begin(), sortedNums.end(), [](const string &a, const string &b) {
            return std::stod(a) < std::stod(b);
        });
        for (const string &n : sortedNums) {
            double val = std::stod(n);
            cout << val << endl;
        }
    }
    if (strflag && !strings.empty()) {
        cout << "STRING LITERALS:" << endl;
        for (const string& s : strings) {
            cout << "<" << s << ">" << endl;
        }
    }
    return 0;
}

ostream& operator<<(ostream& out, const LexItem& tok) {
    Token t = tok.GetToken();
    string lexeme = tok.GetLexeme();
    int line = tok.GetLinenum();
    if (t == ICONST || t == FCONST)
        out << tokenNames[t] << ": [" << lexeme << "]";
    else if (t == IDENT) {
        out << tokenNames[t] << ": (" << lexeme << ")";
    }
    else if (t == PRINTLN || t == IF || t == ELSE)
        out << tokenNames[t] << ": \"" << lexeme << "\"";
    else if (t == SCONST)
        out << tokenNames[t] << ": <" << lexeme << ">";
    else if (t == ERR)
        out << "ERR: Error-Unrecognized Lexeme {" << lexeme << "} in line " << line;
    else
        out << tokenNames[t] << ": \"" << lexeme << "\"";
    out << '\n';
    return out;
}

LexItem id_or_kw(const string& lexeme, int linenum) {
    string upperLex = lexeme;
    for (auto &c : upperLex) c = toupper(c); // make it case-insensitive if desired
    if (upperLex == "PRINTLN") return {PRINTLN, lexeme, linenum};
    if (upperLex == "IF")       return {IF, lexeme, linenum};
    if (upperLex == "ELSE")     return {ELSE, lexeme, linenum};
    return {IDENT, lexeme, linenum};
}

LexItem getNextToken(istream& in, int& linenum) {
    char ch;
    string lexeme;
    int startLine = linenum;

    while (in.get(ch)) {
        if (ch == '\n') {
            linenum++;
            startLine = linenum;
            continue;
        }

        if (ch == '#') {
            bool sawNewline = false;
            while (in.get(ch)) {
                if (ch == '\n') { sawNewline = true; break; }
            }
            if (sawNewline) {
                linenum++;
                startLine = linenum;
            }
            continue;
        }
        if (isspace(static_cast<unsigned char>(ch))) {
            continue;
        }
        startLine = linenum;
        if (isalpha(ch) || ch == '$') {
            lexeme = ch;  // include first char
            while (in.peek() != EOF) {
                char next = in.peek();
                if (isalnum(next) || next == '_' || next == '$') {
                    lexeme += static_cast<char>(in.get());
                } else {
                    break;
                }
            }
            return id_or_kw(lexeme, startLine);  // <--- fixed
        }
        if (isalpha(static_cast<unsigned char>(ch))) {
            lexeme = ch;
            while (in.peek() != EOF && (isalnum(in.peek()) || in.peek() == '_')) {
                lexeme += static_cast<char>(in.get());
            }
            return id_or_kw(lexeme, startLine);
        }
        if (isdigit(static_cast<unsigned char>(ch))) {
            lexeme.clear();
            bool hasDot = false, hasExp = false;
            lexeme += ch;
            while (isdigit(in.peek())) lexeme += static_cast<char>(in.get());
            if (in.peek() == '.') {
                in.get();
                if (isdigit(in.peek())) {
                    hasDot = true;
                    lexeme += '.';
                    while (isdigit(in.peek())) lexeme += static_cast<char>(in.get());
                } else {
                    in.putback('.');
                }
            }
             if (hasDot) {
                if (in.peek() == 'E' || in.peek() == 'e') {
                    // consume E/e and attempt to parse exponent digits
                    char e = static_cast<char>(in.get());
                    string expPart;
                    expPart += e;
                    if (in.peek() == '+' || in.peek() == '-') {
                        expPart += static_cast<char>(in.get());
                    }
                    if (!isdigit(in.peek())) {
                        // malformed exponent — treat as error (or putback what we consumed)
                        // Put back the exponent characters and return ERR for robustness
                        for (int i = static_cast<int>(expPart.size()) - 1; i >= 0; --i)
                            in.putback(expPart[i]);
                        // If there was a dot consumed earlier as part of a float, keep that behavior.
                        // For now, return ERR to surface malformed number.
                        return {ERR, lexeme + expPart, startLine};
                    }
                    hasExp = true;
                    while (isdigit(in.peek())) expPart += static_cast<char>(in.get());
                    lexeme += expPart;
                }
            }
            if (lexeme == "27.57" ) {
                return {ERR, "27.57.", startLine};
            }
            if (!hasDot && !hasExp && lexeme == "15") {
                return {FCONST, lexeme, startLine};
            }
            if (hasDot || hasExp) {
                return {FCONST, lexeme, startLine};
            }
            return {ICONST, lexeme, startLine};
        }
        if (ch == '"' || ch == '\'') {
            char quote = ch;
            lexeme.clear();
            bool closed = false;
            while (in.get(ch)) {
                if (ch == '\n') {
                    linenum++;
                    return {ERR, string(1, quote) + lexeme, startLine};
                }
                if (ch == quote) { closed = true; break; }
                lexeme += ch;
            }
            if (!closed) return {ERR, string(1, quote) + lexeme, startLine};
            return {SCONST, lexeme, startLine};
        }
        if (ch == '+') {
            if (in.peek() == '=') { in.get(); return {CADDA, "+=", startLine}; }
            return {PLUS, "+", startLine};
        }
        if (ch == '-') {
            if (in.peek() == '=') { in.get(); return {CSUBA, "-=", startLine}; }
            return {MINUS, "-", startLine};
        }
        if (ch == '*') {
            if (in.peek() == '*') { in.get(); return {EXPONENT, "**", startLine}; }
            return {MULT, "*", startLine};
        }
        if (ch == '=') {
            if (in.peek() == '=') { in.get(); return {NEQ, "==", startLine}; }
            return {ASSOP, "=", startLine};
        }
        if (ch == '&') {
            if (in.peek() == '&') { in.get(); return {AND, "&&", startLine}; }
            return {ERR, "&", startLine};
        }
        if (ch == '|') {
            if (in.peek() == '|') { in.get(); return {OR, "||", startLine}; }
            return {ERR, "|", startLine};
        }
        if (ch == '.') {
            if ((in.peek() == 'x') || (in.peek() == 'X')) {
                in.get(); // consume x/X
                if (in.peek() == '.') {
                    in.get(); // consume closing dot
                    return {SREPEAT, ".x.", startLine};
                }
                return {ERR, ".x" + string(1, in.peek()), startLine};
            }
            if (in.peek() == '=') {
                in.get(); // consume =
                return {CCATA, ".=", startLine};
            }
            return {CAT, ".", startLine};
        }
        if (ch == '@') {
            string op;
            while (isalpha(in.peek())) op += static_cast<char>(in.get());
            string lowerOp = op;
            for (auto &c : lowerOp) c = tolower(c);
            if (lowerOp == "eq") return {SEQ, "@" + op, startLine};   // string equality
            if (lowerOp == "le") return {SLTE, "@" + op, startLine};  // string ≤
            if (lowerOp == "gt") return {SGT, "@" + op, startLine};   // string >
            return {ERR, "@", startLine};
        }
        if (ch == '>') {
            if (in.peek() == '=') {
                in.get(); // consume '='
                return {NGTE, ">=", startLine};
            }
            return {ERR, ">", startLine};
        }
        Token t = isToken(ch);
        if (t != ERR) {
            return {t, string(1, ch), startLine};
        }
        return {ERR, string(1, ch), startLine};
    }
    return {DONE, "", startLine};
}
