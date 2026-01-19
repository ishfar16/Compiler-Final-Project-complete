#include <iostream>
#include <sstream>
#include <vector>
#include <map>
#include <cctype>

using namespace std;

//TOKEN DEFINITIONS 

enum TokenType {
    INT, PRINT, ID, NUM,
    ASSIGN, PLUS, MINUS, MUL, DIV,
    SEMI, LPAREN, RPAREN, END
};

struct Token {
    TokenType type;
    string value;
};

//LEXICAL ANALYZER 

class Lexer {
    string input;
    int pos;

public:
    Lexer(string src) : input(src), pos(0) {}

    Token getNextToken() {
        while (pos < input.size() && isspace(input[pos])) pos++;

        if (pos >= input.size()) return {END, ""};

        char ch = input[pos];

// Identifier or keyword

        if (isalpha(ch)) {
            string id;
            while (isalnum(input[pos])) id += input[pos++];
            if (id == "int") return {INT, id};
            if (id == "print") return {PRINT, id};
            return {ID, id};
        }

    // Number

        if (isdigit(ch)) {
            string num;
            while (isdigit(input[pos])) num += input[pos++];
            return {NUM, num};
        }

        pos++;
        switch (ch) {
            case '=': return {ASSIGN, "="};
            case '+': return {PLUS, "+"};
            case '-': return {MINUS, "-"};
            case '*': return {MUL, "*"};
            case '/': return {DIV, "/"};
            case ';': return {SEMI, ";"};
            case '(': return {LPAREN, "("};
            case ')': return {RPAREN, ")"};
        }

        return {END, ""};
    }
};

//PARSER & INTERMEDIATE CODE


class Parser {
    Lexer lexer;
    Token token;
    map<string, int> symbolTable;
    int tempCount = 0;

public:
    Parser(string src) : lexer(src) {
        token = lexer.getNextToken();
    }

    void eat(TokenType t) {
        if (token.type == t)
            token = lexer.getNextToken();
        else {
            cout << "Syntax Error\n";
            exit(1);
        }
    }

    string newTemp() {
        return "t" + to_string(++tempCount);
    }

    string factor() {
        if (token.type == NUM) {
            string val = token.value;
            eat(NUM);
            return val;
        }
        if (token.type == ID) {
            string id = token.value;
            eat(ID);
            return id;
        }
        if (token.type == LPAREN) {
            eat(LPAREN);
            string val = expr();
            eat(RPAREN);
            return val;
        }
        return "";
    }

    string term() {
        string left = factor();
        while (token.type == MUL || token.type == DIV) {
            TokenType op = token.type;
            eat(op);
            string right = factor();
            string t = newTemp();
            cout << t << " = " << left << (op == MUL ? " * " : " / ") << right << endl;
            left = t;
        }
        return left;
    }

    string expr() {
        string left = term();
        while (token.type == PLUS || token.type == MINUS) {
            TokenType op = token.type;
            eat(op);
            string right = term();
            string t = newTemp();
            cout << t << " = " << left << (op == PLUS ? " + " : " - ") << right << endl;
            left = t;
        }
        return left;
    }

    void statement() {
        if (token.type == INT) {
            eat(INT);
            string var = token.value;
            eat(ID);
            symbolTable[var] = 0;
            eat(SEMI);
        }
        else if (token.type == ID) {
            string var = token.value;
            eat(ID);
            eat(ASSIGN);
            string val = expr();
            cout << var << " = " << val << endl;
            eat(SEMI);
        }
        else if (token.type == PRINT) {
            eat(PRINT);
            eat(LPAREN);
            string var = token.value;
            eat(ID);
            eat(RPAREN);
            eat(SEMI);
            cout << "PRINT " << var << endl;
        }
    }

    void program() {
        while (token.type != END)
            statement();
    }
};

//MAIN

int main() {
    // cout << "Enter  C Program :\n\n";

    stringstream buffer;
    buffer << cin.rdbuf();
    string source = buffer.str();

    Parser parser(source);
    cout << "\n--- Intermediate Code ---\n";
    parser.program();

    return 0;
}
