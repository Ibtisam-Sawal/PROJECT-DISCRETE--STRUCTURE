/*
 * =====================================================================
 *  Discrete Structures - Semester Project (Fall 2026)
 *  Question 1 - Part (b): Testing Rules of Inference
 * ---------------------------------------------------------------------
 *  Group members : ______________________  Roll No: ____________
 *                  ______________________  Roll No: ____________
 * ---------------------------------------------------------------------
 *  How the program works
 *   1. Every premise and the conclusion is read as text, validated and
 *      turned into a binary expression tree (same parser as Part a).
 *   2. A truth table is built over all variables of the argument.
 *   3. A row where ALL premises are true is a "critical row".
 *   4. The argument is VALID when the conclusion is true in every
 *      critical row. Otherwise it is printed as "False" together with
 *      one counterexample row (premises true, conclusion false).
 *
 *  Concepts used: variables, loops, functions, strings, arrays, enum,
 *  classes (OOP), array-based stacks, binary trees and recursion.
 *
 *  Input symbols:  NOT ~   AND &   OR |   IMPLIES ->   IFF <->
 *  (Unicode ¬ ∧ ∨ → ↔ are accepted too.)  Constants: T  F
 * =====================================================================
 * 
 *  Name: Zeeshan Ali 
 * Roll no. : 25F-0668
 */

#include <iostream>
#include <string>
#include <cstdlib>
using namespace std;

/* ------------------------------ limits ------------------------------ */
const int CAPACITY = 200;       // size of the token array and the stacks
const int MAX_PREMISES = 8;     // premises in one argument
const int MAX_ARG_VARS = 6;     // variables in one argument (64 rows)

// Set to false if your console shows strange characters instead of ¬ ∧ ∨ → ↔
const bool SHOW_UNICODE = true;

/* Every token and every tree node has one of these types */
enum Symbol { VAR, TRUE_CONST, FALSE_CONST, NOT_OP, AND_OP, OR_OP,
              IMP_OP, IFF_OP, LEFT_PAREN, RIGHT_PAREN };

/* ===================================================================
 *                        Small helper functions
 * =================================================================== */
string intToStr(int x)
{
    if (x == 0) return "0";
    string s = "";
    bool negative = (x < 0);
    if (negative) x = -x;
    while (x > 0) {
        s = char('0' + x % 10) + s;
        x = x / 10;
    }
    if (negative) s = "-" + s;
    return s;
}

bool isLetter(char c) { return (c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z'); }
bool isDigit(char c)  { return c >= '0' && c <= '9'; }

// true if text 'pattern' starts at position i of s
bool matchAt(const string& s, int i, const string& pattern)
{
    return s.compare(i, pattern.length(), pattern) == 0;
}

string trim(const string& s)
{
    int start = 0, end = (int)s.length() - 1;
    while (start <= end && (s[start] == ' ' || s[start] == '\t' || s[start] == '\r')) start++;
    while (end >= start && (s[end] == ' ' || s[end] == '\t' || s[end] == '\r')) end--;
    return s.substr(start, end - start + 1);
}

// number of characters shown on screen (a Unicode symbol uses 2-3 bytes)
int displayWidth(const string& s)
{
    int width = 0;
    for (int i = 0; i < (int)s.length(); i++)
        if (((unsigned char)s[i] & 0xC0) != 0x80) width++;
    return width;
}

// how an operator is printed on the screen
string symbolText(Symbol s)
{
    if (SHOW_UNICODE) {
        if (s == NOT_OP) return "\xC2\xAC";          // ¬
        if (s == AND_OP) return "\xE2\x88\xA7";      // ∧
        if (s == OR_OP)  return "\xE2\x88\xA8";      // ∨
        if (s == IMP_OP) return "\xE2\x86\x92";      // →
        if (s == IFF_OP) return "\xE2\x86\x94";      // ↔
    } else {
        if (s == NOT_OP) return "~";
        if (s == AND_OP) return "&";
        if (s == OR_OP)  return "|";
        if (s == IMP_OP) return "->";
        if (s == IFF_OP) return "<->";
    }
    if (s == TRUE_CONST)  return "T";
    if (s == FALSE_CONST) return "F";
    if (s == LEFT_PAREN)  return "(";
    if (s == RIGHT_PAREN) return ")";
    return "?";
}

bool isBinary(Symbol s)  { return s == AND_OP || s == OR_OP || s == IMP_OP || s == IFF_OP; }
bool isOperand(Symbol s) { return s == VAR || s == TRUE_CONST || s == FALSE_CONST; }

/* ===================================================================
 *                       Binary expression tree
 * =================================================================== */
struct Node {
    Symbol type;     // VAR, TRUE_CONST, FALSE_CONST, NOT_OP, AND_OP ...
    char letter;     // name of the variable (only when type == VAR)
    Node* left;      // NOT uses only the left child
    Node* right;
};

Node* newNode(Symbol type, Node* left, Node* right)
{
    Node* n = new Node;
    n->type = type;
    n->letter = ' ';
    n->left = left;
    n->right = right;
    return n;
}

Node* newLeaf(Symbol type, char letter)
{
    Node* n = newNode(type, NULL, NULL);
    n->letter = letter;
    return n;
}

void deleteTree(Node* n)
{
    if (n == NULL) return;
    deleteTree(n->left);
    deleteTree(n->right);
    delete n;
}

string treeToString(Node* n);

// children that are binary operations are written inside brackets
string wrapped(Node* n)
{
    if (isBinary(n->type)) return "(" + treeToString(n) + ")";
    return treeToString(n);
}

string treeToString(Node* n)
{
    if (n->type == VAR) return string(1, n->letter);
    if (n->type == TRUE_CONST) return "T";
    if (n->type == FALSE_CONST) return "F";
    if (n->type == NOT_OP) return symbolText(NOT_OP) + wrapped(n->left);
    return wrapped(n->left) + " " + symbolText(n->type) + " " + wrapped(n->right);
}

// value[] holds the truth value of every variable (index = its letter)
bool evaluate(Node* n, bool value[])
{
    switch (n->type) {
        case VAR:         return value[(int)n->letter];
        case TRUE_CONST:  return true;
        case FALSE_CONST: return false;
        case NOT_OP:      return !evaluate(n->left, value);
        case AND_OP:      return evaluate(n->left, value) && evaluate(n->right, value);
        case OR_OP:       return evaluate(n->left, value) || evaluate(n->right, value);
        case IMP_OP:      return !evaluate(n->left, value) || evaluate(n->right, value);
        case IFF_OP:      return evaluate(n->left, value) == evaluate(n->right, value);
        default:          return false;
    }
}

// marks every variable letter that appears in the tree
void markVariables(Node* n, bool used[])
{
    if (n == NULL) return;
    if (n->type == VAR) used[(int)n->letter] = true;
    markVariables(n->left, used);
    markVariables(n->right, used);
}

/* ===================================================================
 *                 Array based stacks (used by the parser)
 * =================================================================== */
class NodeStack {
private:
    Node* items[CAPACITY];
    int top;
public:
    NodeStack() { top = -1; }
    void push(Node* n)   { items[++top] = n; }
    Node* pop()          { return items[top--]; }
    bool isEmpty()       { return top == -1; }
};

class SymbolStack {
private:
    Symbol items[CAPACITY];
    int top;
public:
    SymbolStack() { top = -1; }
    void push(Symbol s)  { items[++top] = s; }
    Symbol pop()         { return items[top--]; }
    Symbol peek()        { return items[top]; }
    bool isEmpty()       { return top == -1; }
};

/* ===================================================================
 *        EquationReader : tokenizer + validation + tree building
 * =================================================================== */
struct Token {
    Symbol type;
    char letter;    // variable name (only for VAR)
    string text;    // the symbol exactly as the user typed it
};

class EquationReader {
private:
    Token tokens[CAPACITY];
    int tokenCount;
    string errorMessage;

    bool tokenize(const string& s);
    bool checkSyntax();
    void applyOperator(Symbol op, NodeStack& nodes);
    int precedence(Symbol s);

public:
    EquationReader() { tokenCount = 0; errorMessage = ""; }
    bool validate(const string& input);
    Node* buildTree();
    string getError() { return errorMessage; }
};

// Splits the input into tokens. Rejects unknown symbols and long names.
bool EquationReader::tokenize(const string& s)
{
    tokenCount = 0;
    int i = 0, length = (int)s.length();

    while (i < length) {
        char c = s[i];
        if (c == ' ' || c == '\t' || c == '\r' || c == '\n') { i++; continue; }

        if (tokenCount >= CAPACITY) {
            errorMessage = "Error: the equation is far too long.";
            return false;
        }

        Token t;
        t.letter = ' ';

        if (isLetter(c) || isDigit(c) || c == '_') {
            // read the complete word, e.g. "p", "pq", "x1", "var"
            int start = i;
            while (i < length && (isLetter(s[i]) || isDigit(s[i]) || s[i] == '_')) i++;
            string word = s.substr(start, i - start);

            if (!isLetter(word[0])) {
                errorMessage = "Error: unknown symbol \"" + word + "\".";
                return false;
            }
            if (word.length() > 1) {
                errorMessage = "Error: variable \"" + word + "\" is longer than 1 character.";
                return false;
            }
            if (c == 'T')      t.type = TRUE_CONST;
            else if (c == 'F') t.type = FALSE_CONST;
            else             { t.type = VAR; t.letter = c; }
            t.text = word;
        }
        else if (c == '(') { t.type = LEFT_PAREN;  t.text = "("; i++; }
        else if (c == ')') { t.type = RIGHT_PAREN; t.text = ")"; i++; }
        else if (c == '~' || c == '!') { t.type = NOT_OP; t.text = string(1, c); i++; }
        else if (c == '&' || c == '^' || c == '*') {
            t.type = AND_OP; t.text = string(1, c); i++;
            if (c == '&' && i < length && s[i] == '&') { t.text = "&&"; i++; }
        }
        else if (c == '|' || c == '+') {
            t.type = OR_OP; t.text = string(1, c); i++;
            if (c == '|' && i < length && s[i] == '|') { t.text = "||"; i++; }
        }
        else if (matchAt(s, i, "<->") || matchAt(s, i, "<=>")) {
            t.type = IFF_OP; t.text = s.substr(i, 3); i += 3;
        }
        else if (matchAt(s, i, "->") || matchAt(s, i, "=>")) {
            t.type = IMP_OP; t.text = s.substr(i, 2); i += 2;
        }
        else if (matchAt(s, i, "\xC2\xAC"))     { t.type = NOT_OP; t.text = s.substr(i, 2); i += 2; }
        else if (matchAt(s, i, "\xE2\x88\xA7")) { t.type = AND_OP; t.text = s.substr(i, 3); i += 3; }
        else if (matchAt(s, i, "\xE2\x88\xA8")) { t.type = OR_OP;  t.text = s.substr(i, 3); i += 3; }
        else if (matchAt(s, i, "\xE2\x86\x92") || matchAt(s, i, "\xE2\x87\x92")) {
            t.type = IMP_OP; t.text = s.substr(i, 3); i += 3;          // → or ⇒
        }
        else if (matchAt(s, i, "\xE2\x86\x94") || matchAt(s, i, "\xE2\x87\x94")) {
            t.type = IFF_OP; t.text = s.substr(i, 3); i += 3;          // ↔ or ⇔
        }
        else {
            // unknown symbol: take one complete (possibly multi-byte) character
            int size = 1;
            unsigned char u = (unsigned char)c;
            if (u >= 0xF0) size = 4; else if (u >= 0xE0) size = 3; else if (u >= 0xC0) size = 2;
            errorMessage = "Error: unknown symbol '" + s.substr(i, size) + "'.";
            return false;
        }
        tokens[tokenCount++] = t;
    }

    if (tokenCount == 0) {
        errorMessage = "Error: the equation is empty.";
        return false;
    }
    return true;
}

// Checks brackets, two operators in a row, missing operands, etc.
bool EquationReader::checkSyntax()
{
    // 1) brackets must be balanced
    int depth = 0;
    for (int k = 0; k < tokenCount; k++) {
        if (tokens[k].type == LEFT_PAREN) depth++;
        if (tokens[k].type == RIGHT_PAREN) {
            depth--;
            if (depth < 0) {
                errorMessage = "Error: unbalanced parentheses (a ')' has no matching '(').";
                return false;
            }
        }
    }
    if (depth != 0) {
        errorMessage = "Error: unbalanced parentheses (" + intToStr(depth) + " '(' not closed).";
        return false;
    }

    // 2) operands and operators must alternate correctly
    bool expectOperand = true;
    for (int k = 0; k < tokenCount; k++) {
        Symbol s = tokens[k].type;
        if (expectOperand) {
            if (isOperand(s)) expectOperand = false;
            else if (s == NOT_OP || s == LEFT_PAREN) { /* still waiting for an operand */ }
            else if (isBinary(s)) {
                if (k > 0 && isBinary(tokens[k - 1].type))
                    errorMessage = "Error: two operators in a row ('" + tokens[k - 1].text +
                                   "' followed by '" + tokens[k].text + "').";
                else
                    errorMessage = "Error: missing operand before '" + tokens[k].text + "'.";
                return false;
            }
            else {   // ')'
                if (k > 0 && tokens[k - 1].type == LEFT_PAREN)
                    errorMessage = "Error: empty parentheses '()'.";
                else
                    errorMessage = "Error: missing operand before ')'.";
                return false;
            }
        } else {
            if (isBinary(s)) expectOperand = true;
            else if (s == RIGHT_PAREN) { /* fine */ }
            else {
                errorMessage = "Error: missing operator between '" + tokens[k - 1].text +
                               "' and '" + tokens[k].text + "'.";
                return false;
            }
        }
    }
    if (expectOperand) {
        errorMessage = "Error: missing operand at the end of the equation.";
        return false;
    }
    return true;
}

// checks symbols, variable names and syntax of one formula
bool EquationReader::validate(const string& input)
{
    if (!tokenize(input)) return false;
    return checkSyntax();
}

// higher number = binds stronger
int EquationReader::precedence(Symbol s)
{
    if (s == NOT_OP) return 5;
    if (s == AND_OP) return 4;
    if (s == OR_OP)  return 3;
    if (s == IMP_OP) return 2;
    if (s == IFF_OP) return 1;
    return 0;
}

void EquationReader::applyOperator(Symbol op, NodeStack& nodes)
{
    if (op == NOT_OP) {
        Node* a = nodes.pop();
        nodes.push(newNode(NOT_OP, a, NULL));
    } else {
        Node* b = nodes.pop();
        Node* a = nodes.pop();
        nodes.push(newNode(op, a, b));
    }
}

// Shunting-yard: one stack for operators and one stack for sub-trees.
// -> is right associative, the other binary operators are left associative.
Node* EquationReader::buildTree()
{
    NodeStack nodes;
    SymbolStack ops;

    for (int k = 0; k < tokenCount; k++) {
        Symbol s = tokens[k].type;
        if (isOperand(s)) {
            nodes.push(newLeaf(s, tokens[k].letter));
        }
        else if (s == NOT_OP || s == LEFT_PAREN) {
            ops.push(s);
        }
        else if (s == RIGHT_PAREN) {
            while (ops.peek() != LEFT_PAREN) applyOperator(ops.pop(), nodes);
            ops.pop();                                   // remove '('
        }
        else {                                            // binary operator
            while (!ops.isEmpty() && ops.peek() != LEFT_PAREN &&
                   (precedence(ops.peek()) > precedence(s) ||
                    (precedence(ops.peek()) == precedence(s) && s != IMP_OP)))
                applyOperator(ops.pop(), nodes);
            ops.push(s);
        }
    }
    while (!ops.isEmpty()) applyOperator(ops.pop(), nodes);
    return nodes.pop();
}

/* ===================================================================
 *                 Argument : premises and a conclusion
 * =================================================================== */
string thereforeSign()
{
    return SHOW_UNICODE ? "\xE2\x88\xB4" : "therefore";      // ∴
}

// writes s in the middle of a column of the given width
string centre(const string& s, int width)
{
    int space = width - displayWidth(s);
    int leftPart = space / 2;
    string result = "";
    for (int i = 0; i < leftPart; i++) result += ' ';
    result += s;
    for (int i = 0; i < space - leftPart; i++) result += ' ';
    return result;
}

class Argument {
private:
    string premiseText[MAX_PREMISES];
    Node* premise[MAX_PREMISES];
    int premiseCount;
    Node* conclusion;

    char vars[128];             // variables in alphabetical order
    int varCount;
    string header[MAX_ARG_VARS + MAX_PREMISES + 1];
    int width[MAX_ARG_VARS + MAX_PREMISES + 1];
    int columns;

    Node* parse(const string& text, string& error);
    void prepareColumns();
    void printHeader();
    void printRow(bool value[], bool critical, bool showMark);

public:
    Argument();
    ~Argument();
    bool addPremise(const string& text, string& error);
    bool setConclusion(const string& text, string& error);
    string describe();
    bool test();                // prints the result, returns true if valid
};

Argument::Argument()
{
    premiseCount = 0;
    conclusion = NULL;
    varCount = 0;
    columns = 0;
}

Argument::~Argument()
{
    for (int i = 0; i < premiseCount; i++) deleteTree(premise[i]);
    deleteTree(conclusion);
}

Node* Argument::parse(const string& text, string& error)
{
    EquationReader reader;
    if (!reader.validate(text)) {
        error = reader.getError() + "  (in \"" + text + "\")";
        return NULL;
    }
    return reader.buildTree();
}

bool Argument::addPremise(const string& text, string& error)
{
    if (premiseCount >= MAX_PREMISES) {
        error = "Error: at most " + intToStr(MAX_PREMISES) + " premises are allowed.";
        return false;
    }
    Node* tree = parse(text, error);
    if (tree == NULL) return false;
    premiseText[premiseCount] = text;
    premise[premiseCount++] = tree;
    return true;
}

bool Argument::setConclusion(const string& text, string& error)
{
    Node* tree = parse(text, error);
    if (tree == NULL) return false;
    deleteTree(conclusion);
    conclusion = tree;
    return true;
}

// e.g.  "p → q, p  ∴  q"
string Argument::describe()
{
    string s = "";
    for (int i = 0; i < premiseCount; i++) {
        if (i > 0) s += ", ";
        s += treeToString(premise[i]);
    }
    return s + "  " + thereforeSign() + "  " + treeToString(conclusion);
}

void Argument::prepareColumns()
{
    bool used[128] = { false };
    for (int i = 0; i < premiseCount; i++) markVariables(premise[i], used);
    markVariables(conclusion, used);
    varCount = 0;
    for (int c = 0; c < 128; c++)
        if (used[c]) vars[varCount++] = (char)c;

    columns = 0;
    for (int k = 0; k < varCount; k++) header[columns++] = string(1, vars[k]);
    for (int i = 0; i < premiseCount; i++) header[columns++] = treeToString(premise[i]);
    header[columns++] = thereforeSign() + " " + treeToString(conclusion);
    for (int c = 0; c < columns; c++) width[c] = displayWidth(header[c]) + 2;
}

void Argument::printHeader()
{
    for (int c = 0; c < columns; c++) cout << centre(header[c], width[c]) << "|";
    cout << endl;
    for (int c = 0; c < columns; c++) {
        for (int k = 0; k < width[c]; k++) cout << '-';
        cout << "+";
    }
    cout << endl;
}

void Argument::printRow(bool value[], bool critical, bool showMark)
{
    int c = 0;
    for (int k = 0; k < varCount; k++)
        cout << centre(value[(int)vars[k]] ? "T" : "F", width[c++]) << "|";
    for (int i = 0; i < premiseCount; i++)
        cout << centre(evaluate(premise[i], value) ? "T" : "F", width[c++]) << "|";
    cout << centre(evaluate(conclusion, value) ? "T" : "F", width[c++]) << "|";
    if (showMark && critical) cout << "  <-- critical row";
    cout << endl;
}

bool Argument::test()
{
    prepareColumns();
    cout << "Argument : " << describe() << endl;
    if (varCount > MAX_ARG_VARS) {
        cout << "Error: the argument uses more than " << MAX_ARG_VARS << " variables." << endl;
        return false;
    }

    int rows = 1 << varCount;
    bool value[128] = { false };
    int criticalRows = 0;
    int counterRow = -1;            // first row that breaks the argument

    for (int row = 0; row < rows; row++) {
        for (int k = 0; k < varCount; k++)
            value[(int)vars[k]] = ((row >> (varCount - 1 - k)) & 1) == 0;   // first row = all T
        bool allPremisesTrue = true;
        for (int i = 0; i < premiseCount; i++)
            if (!evaluate(premise[i], value)) allPremisesTrue = false;
        if (allPremisesTrue) {
            criticalRows++;
            if (!evaluate(conclusion, value) && counterRow == -1) counterRow = row;
        }
    }

    if (counterRow == -1) {
        cout << "Result   : Valid" << endl << endl;
        printHeader();
        for (int row = 0; row < rows; row++) {
            bool allPremisesTrue = true;
            for (int k = 0; k < varCount; k++)
                value[(int)vars[k]] = ((row >> (varCount - 1 - k)) & 1) == 0;
            for (int i = 0; i < premiseCount; i++)
                if (!evaluate(premise[i], value)) allPremisesTrue = false;
            printRow(value, allPremisesTrue, true);
        }
        cout << endl << "Critical rows (all premises true): " << criticalRows
             << ". The conclusion is TRUE in every critical row, so the argument is VALID." << endl;
        return true;
    }

    cout << "Result   : False   (the argument is NOT valid)" << endl << endl;
    cout << "Counterexample row:" << endl;
    printHeader();
    for (int k = 0; k < varCount; k++)
        value[(int)vars[k]] = ((counterRow >> (varCount - 1 - k)) & 1) == 0;
    printRow(value, true, false);
    cout << endl << "With ";
    for (int k = 0; k < varCount; k++) {
        if (k > 0) cout << ", ";
        cout << vars[k] << " = " << (value[(int)vars[k]] ? 'T' : 'F');
    }
    cout << " every premise is TRUE but the conclusion is FALSE." << endl;
    return false;
}

/* ===================================================================
 *                    Built-in rules and test cases
 *   premises are separated by commas
 * =================================================================== */
const int RULE_COUNT = 9;
string ruleName[RULE_COUNT] = {
    "Modus Ponens", "Modus Tollens", "Hypothetical Syllogism",
    "Disjunctive Syllogism", "Addition", "Simplification",
    "Conjunction", "Resolution", "Constructive Dilemma" };
string rulePremises[RULE_COUNT] = {
    "p -> q, p", "p -> q, ~q", "p -> q, q -> r",
    "p | q, ~p", "p", "p & q",
    "p, q", "p | q, ~p | r", "(p -> q) & (r -> s), p | r" };
string ruleConclusion[RULE_COUNT] = {
    "q", "~p", "p -> r", "q", "p | q", "p", "p & q", "q | r", "q | s" };

const int TEST_COUNT = 6;
string testPremises[TEST_COUNT] = {
    "p -> q, p", "p -> q, q -> r", "p | q, ~p",
    "p -> q, q", "p -> q, ~p", "(p -> q) & (r -> s), p | r" };
string testConclusion[TEST_COUNT] = { "q", "p -> r", "q", "p", "~q", "q | s" };

// builds an argument from "premise1, premise2, ..." and a conclusion
bool runArgument(const string& title, const string& premiseList, const string& conclusionText)
{
    Argument argument;
    string error;
    string current = "";
    for (int i = 0; i <= (int)premiseList.length(); i++) {
        if (i == (int)premiseList.length() || premiseList[i] == ',') {
            if (!argument.addPremise(trim(current), error)) { cout << error << endl; return false; }
            current = "";
        } else {
            current += premiseList[i];
        }
    }
    if (!argument.setConclusion(conclusionText, error)) { cout << error << endl; return false; }

    cout << endl << "==================================================================" << endl;
    cout << title << endl;
    cout << "==================================================================" << endl;
    return argument.test();
}

void testAllRules()
{
    bool result[RULE_COUNT];
    for (int i = 0; i < RULE_COUNT; i++)
        result[i] = runArgument("Rule " + intToStr(i + 1) + ": " + ruleName[i],
                                rulePremises[i], ruleConclusion[i]);

    cout << endl << "Summary of the rules of inference" << endl;
    cout << "---------------------------------------" << endl;
    for (int i = 0; i < RULE_COUNT; i++) {
        cout << i + 1 << ". " << ruleName[i];
        for (int s = (int)ruleName[i].length(); s < 26; s++) cout << ' ';
        cout << (result[i] ? "Valid" : "False") << endl;
    }
}

void runTestCases()
{
    bool result[TEST_COUNT];
    for (int i = 0; i < TEST_COUNT; i++)
        result[i] = runArgument("Test case " + intToStr(i + 1), testPremises[i], testConclusion[i]);

    cout << endl << "Summary of the test cases" << endl;
    cout << "---------------------------------------" << endl;
    for (int i = 0; i < TEST_COUNT; i++)
        cout << "Test " << i + 1 << ": " << (result[i] ? "Valid" : "False") << endl;
}

void ownArgument()
{
    Argument argument;
    string line, error;

    cout << "Number of premises (1-" << MAX_PREMISES << "): ";
    if (!getline(cin, line)) return;
    int count = atoi(trim(line).c_str());
    if (count < 1 || count > MAX_PREMISES) {
        cout << "Error: please enter a number from 1 to " << MAX_PREMISES << "." << endl;
        return;
    }
    for (int i = 1; i <= count; i++) {
        cout << "Premise " << i << ": ";
        if (!getline(cin, line)) return;
        if (!argument.addPremise(trim(line), error)) { cout << error << endl; return; }
    }
    cout << "Conclusion: ";
    if (!getline(cin, line)) return;
    if (!argument.setConclusion(trim(line), error)) { cout << error << endl; return; }

    cout << endl << "==================================================================" << endl;
    cout << "Your own argument" << endl;
    cout << "==================================================================" << endl;
    argument.test();
}

int main()
{
#ifdef _WIN32
    if (SHOW_UNICODE) system("chcp 65001 > nul");   // lets Windows show ¬ ∧ ∨ → ↔ ∴
#endif
    cout << "=============================================================" << endl;
    cout << "  Q1 (b)  Testing Rules of Inference with Truth Tables" << endl;
    cout << "=============================================================" << endl;
    cout << "Type operators as:  NOT ~   AND &   OR |   IMPLIES ->   IFF <->" << endl;

    while (true) {
        cout << endl << "-------------------- MENU --------------------" << endl;
        cout << "1. Test the 9 rules of inference" << endl;
        cout << "2. Run the 6 test cases from the project" << endl;
        cout << "3. Test your own argument" << endl;
        cout << "0. Exit" << endl;
        cout << "Enter choice: ";

        string choice;
        if (!getline(cin, choice)) break;
        choice = trim(choice);

        if (choice == "1") testAllRules();
        else if (choice == "2") runTestCases();
        else if (choice == "3") ownArgument();
        else if (choice == "0") break;
        else cout << "Invalid choice, please enter 0 to 3." << endl;
    }
    cout << endl << "Program ended." << endl;
    return 0;
}
