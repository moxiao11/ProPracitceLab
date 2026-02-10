#include <iostream>
#include <string>
#include <vector>
#include <unordered_map>
#include <cctype>
#include <algorithm>
#include <cassert>
using namespace std;

// ----------------------------
// 词法分析器（Lexer）：将输入字符串分割成 Token
// ----------------------------
enum TokenType {
    TOKEN_INT, TOKEN_IDENTIFIER, TOKEN_ASSIGN,
    TOKEN_PLUS, TOKEN_MINUS, TOKEN_MUL, TOKEN_DIV,
    TOKEN_LPAREN, TOKEN_RPAREN, TOKEN_PRINT,
    TOKEN_SEMICOLON, TOKEN_EOF
};

struct Token {
    TokenType type;
    string value;
    Token(TokenType t, string v = "") : type(t), value(v) {}
};

class Lexer {
    string source;
    size_t position;
    char currentChar;

public:
    Lexer(const string& text) {
        // TODO : initialize the source ,position with 0 and currentChar
    }

    void advance() {
        // TODO: Move the position pointer one character forward.
        // 1. Increment the 'position' variable.
        // 2. Check if the new position is still within 'source.size()'.
        // 3. Update 'currentChar' to the character at the new position,
        //    or set it to '\0' (null terminator) if we reached the end.
    }

    void skipWhitespace() {
        // TODO: Consume all consecutive whitespace characters.
        // 1. While 'currentChar' is not null AND it is a whitespace (use isspace()).
        // 2. Call advance() to move to the next character.
    }

    string parseInteger() {
        // TODO: Read a sequence of digits and return them as a string.
        // 1. Create an empty string 'result'.
        // 2. While 'currentChar' is a digit (use isdigit()):
        //    a. Append 'currentChar' to 'result'.
        //    b. Call advance().
        // 3. Return the final string.
    }

    string parseIdentifier() {
        // TODO: Read a sequence of alphanumeric characters/underscores.
        // 1. Create an empty string 'result'.
        // 2. While 'currentChar' is alphanumeric (isalnum()) OR an underscore '_':
        //    a. Append 'currentChar' to 'result'.
        //    b. Call advance().
        // 3. Return the final string.
    }

    Token getNextToken() {
        // TODO: Handle digits (TOKEN_INT)

        // TODO: Handle identifiers and keywords (TOKEN_PRINT, TOKEN_IDENTIFIER)

        // TODO: Handle operators (=, +, -, *, /, (, ), ;)
    }
};

// ----------------------------
// 抽象语法树（AST）节点
// ----------------------------
struct ASTNode { virtual ~ASTNode() {} };

struct BinaryOpNode : ASTNode {
    ASTNode *left, *right;
    Token op;
    BinaryOpNode(ASTNode* l, Token o, ASTNode* r) : left(l), op(o), right(r) {}
    ~BinaryOpNode() { delete left; delete right; }
};

struct IntegerNode : ASTNode {
    int value;
    IntegerNode(int v) : value(v) {}
};

struct VariableNode : ASTNode {
    string name;
    VariableNode(const string& n) : name(n) {}
};

struct AssignmentNode : ASTNode {
    string name;
    ASTNode* expr;
    AssignmentNode(const string& n, ASTNode* e) : name(n), expr(e) {}
    ~AssignmentNode() { delete expr; }
};

struct PrintNode : ASTNode {
    ASTNode* expr;
    PrintNode(ASTNode* e) : expr(e) {}
    ~PrintNode() { delete expr; }
};

// ----------------------------
// 解析器（Parser）：递归下降法构建 AST
// ----------------------------
class Parser {
    Lexer& lexer;
    Token currentToken;

    void eat(TokenType t) {
        if (currentToken.type == t) currentToken = lexer.getNextToken();
        else exit(1);
    }

public:
    Parser(Lexer& l) : lexer(l), currentToken(lexer.getNextToken()) {}

    ASTNode* parseFactor() {
        // TODO: If TOKEN_INT, return IntegerNode
        // TODO: If TOKEN_IDENTIFIER, return VariableNode
        // TODO: If TOKEN_LPAREN, eat '(', parseExpression, then eat ')'
    }

    ASTNode* parseTerm() {
        ASTNode* node = parseFactor();
        // TODO: While currentToken is TOKEN_MUL or TOKEN_DIV:
        // 1. Capture the operator
        // 2. Advance (eat) the token
        // 3. Create a new BinaryOpNode(node, op, parseFactor())
    }

    ASTNode* parseExpression() {
        ASTNode* node = parseTerm();
        // TODO: While currentToken is TOKEN_PLUS or TOKEN_MINUS:
        // 1. Capture the operator
        // 2. Advance (eat) the token
        // 3. Create a new BinaryOpNode(node, op, parseTerm())
    }

    ASTNode* parseStatement() {
        // TODO: If IntegerNode, return its value.

        // TODO: If VariableNode, look up value in variableTable.

        // TODO: If BinaryOpNode, evaluate left and right children, then apply the operator (+, -, *, /).

        // TODO: If AssignmentNode, evaluate the expr and store it in variableTable[name].

        // TODO: If PrintNode, evaluate expr and std::cout the result.
    }
};

// ----------------------------
// 解释器（Interpreter）：求值
// ----------------------------
class Interpreter {
    unordered_map<string, int> variableTable;

public:
    int evaluate(ASTNode* node) {
        if (!node) return 0;
        if (auto n = dynamic_cast<IntegerNode*>(node)) return n->value;
        if (auto n = dynamic_cast<VariableNode*>(node)) return variableTable[n->name];
        if (auto n = dynamic_cast<BinaryOpNode*>(node)) {
            int l = evaluate(n->left), r = evaluate(n->right);
            if (n->op.type == TOKEN_PLUS) return l + r;
            if (n->op.type == TOKEN_MINUS) return l - r;
            if (n->op.type == TOKEN_MUL) return l * r;
            if (n->op.type == TOKEN_DIV) return (r != 0) ? l / r : 0;
        }
        if (auto n = dynamic_cast<AssignmentNode*>(node)) {
            return variableTable[n->name] = evaluate(n->expr);
        }
        if (auto n = dynamic_cast<PrintNode*>(node)) {
            int val = evaluate(n->expr);
            cout << val << endl;
            return val;
        }
        return 0;
    }
};

void testOJ() ;
void testLexer() ;
void testParseFactor() ;
void testParseTerm() ;
void testParseExpression() ;
void printAST(ASTNode* node) ;

// ----------------------------
// OJ 主函数
// ----------------------------
int main() {
    testOJ() ;
    // testLexer() ;
    // testParseExpression();
    // testParseTerm();
    // testParseFactor();
    return 0;
}

void testOJ() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    string line;
    Interpreter interpreter;

    // 逐行读取 OJ 输入
    while (getline(cin, line)) {
        if (line.empty() || line[0] == '#') continue;

        Lexer lexer(line);
        Parser parser(lexer);

        // 只要当前行还有 Token，就持续解析语句a
        ASTNode* tree = parser.parseStatement();
        if (tree) {
            interpreter.evaluate(tree);
            delete tree; // 释放内存
        }
    }
}
void testLexer() {
    cout << "--- Starting Lexer Unit Tests ---" << endl;

    // 测试用例 1: 基础赋值与算术
    {
        string input = "x = 10 + 5 * 2;";
        Lexer lexer(input);

        // 我们期望的 Token 顺序
        vector<TokenType> expected = {
            TOKEN_IDENTIFIER, TOKEN_ASSIGN, TOKEN_INT,
            TOKEN_PLUS, TOKEN_INT, TOKEN_MUL, TOKEN_INT,
            TOKEN_SEMICOLON, TOKEN_EOF
        };

        for (TokenType type : expected) {
            Token t = lexer.getNextToken();
            if (t.type == type) {
                cout << "[PASS] Matched Token type: " << type << endl;
            } else {
                cout << "[FAIL] Expected " << type << " but got " << t.type << endl;
                assert(false); // 如果失败则停止程序
            }
        }
    }

    // 测试用例 2: 带括号的表达式与 print
    {
        string input = "print( (1 + a) / 2 )";
        Lexer lexer(input);
        vector<TokenType> expected = {
            TOKEN_PRINT, TOKEN_LPAREN, TOKEN_LPAREN, TOKEN_INT,
            TOKEN_PLUS, TOKEN_IDENTIFIER, TOKEN_RPAREN,
            TOKEN_DIV, TOKEN_INT, TOKEN_RPAREN, TOKEN_EOF
        };

        for (TokenType type : expected) {
            assert(lexer.getNextToken().type == type);
        }
        cout << "[PASS] Complex expression test passed!" << endl;
    }

    cout << "--- All Lexer Tests Passed! ---" << endl << endl;
}// 打印 AST，辅助测试
void printAST(ASTNode* node) {
    if (!node) { cout << "null"; return; }
    if (auto n = dynamic_cast<IntegerNode*>(node)) {
        cout << n->value;
    } else if (auto n = dynamic_cast<VariableNode*>(node)) {
        cout << n->name;
    } else if (auto n = dynamic_cast<BinaryOpNode*>(node)) {
        cout << "(";
        printAST(n->left);
        switch (n->op.type) {
            case TOKEN_PLUS: cout << " + "; break;
            case TOKEN_MINUS: cout << " - "; break;
            case TOKEN_MUL: cout << " * "; break;
            case TOKEN_DIV: cout << " / "; break;
            default: break;
        }
        printAST(n->right);
        cout << ")";
    }
}

// ----------------------------
// 测试 parseFactor
// ----------------------------
void testParseFactor() {
    {
        Lexer lexer("123");
        Parser parser(lexer);
        ASTNode* node = parser.parseFactor();
        assert(dynamic_cast<IntegerNode*>(node) && dynamic_cast<IntegerNode*>(node)->value == 123);
        delete node;
    }

    {
        Lexer lexer("x");
        Parser parser(lexer);
        ASTNode* node = parser.parseFactor();
        assert(dynamic_cast<VariableNode*>(node) && dynamic_cast<VariableNode*>(node)->name == "x");
        delete node;
    }

    {
        Lexer lexer("(5)");
        Parser parser(lexer);
        ASTNode* node = parser.parseFactor();
        assert(dynamic_cast<IntegerNode*>(node) && dynamic_cast<IntegerNode*>(node)->value == 5);
        delete node;
    }

    cout << "[PASS] parseFactor tests passed!" << endl;
}

// ----------------------------
// 测试 parseTerm
// ----------------------------
void testParseTerm() {
    {
        Lexer lexer("2*3");
        Parser parser(lexer);
        ASTNode* node = parser.parseTerm();
        auto bin = dynamic_cast<BinaryOpNode*>(node);
        assert(bin && dynamic_cast<IntegerNode*>(bin->left)->value == 2 &&
               dynamic_cast<IntegerNode*>(bin->right)->value == 3 &&
               bin->op.type == TOKEN_MUL);
        delete node;
    }

    {
        Lexer lexer("4/2*5");
        Parser parser(lexer);
        ASTNode* node = parser.parseTerm();
        printAST(node); cout << endl; // 打印结构: ((4 / 2) * 5)
        delete node;
    }

    cout << "[PASS] parseTerm tests passed!" << endl;
}

// ----------------------------
// 测试 parseExpression
// ----------------------------
void testParseExpression() {
    {
        Lexer lexer("1+2");
        Parser parser(lexer);
        ASTNode* node = parser.parseExpression();
        auto bin = dynamic_cast<BinaryOpNode*>(node);
        assert(bin && bin->op.type == TOKEN_PLUS &&
               dynamic_cast<IntegerNode*>(bin->left)->value == 1 &&
               dynamic_cast<IntegerNode*>(bin->right)->value == 2);
        delete node;
    }

    {
        Lexer lexer("1+2*3-4");
        Parser parser(lexer);
        ASTNode* node = parser.parseExpression();
        printAST(node); cout << endl; // 打印结构: (1 + (2 * 3) - 4)
        delete node;
    }

    {
        Lexer lexer("(1+2)*3");
        Parser parser(lexer);
        ASTNode* node = parser.parseExpression();
        printAST(node); cout << endl; // 打印结构: ((1 + 2) * 3)
        delete node;
    }

    cout << "[PASS] parseExpression tests passed!" << endl;
}