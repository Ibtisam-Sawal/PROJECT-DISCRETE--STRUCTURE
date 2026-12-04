/*
 * =====================================================================
 *  Discrete Structures - Semester Project (Fall 2026)
 *  Question 1 - Part (a): Simplification Using Logic Laws
 * ---------------------------------------------------------------------
 *  Group members : ______________________  Roll No: ____________
 *                  ______________________  Roll No: ____________
 * ---------------------------------------------------------------------
 *  How the program works
 *   1. The equation is read at run time and split into tokens.
 *   2. The tokens are validated (variables, length, operators, syntax)
 *      and the reason for any rejection is printed.
 *   3. A binary expression tree is built from the tokens using two
 *      stacks (the shunting-yard method).
 *   4. Laws are applied ONE AT A TIME in a FIXED PRIORITY ORDER.
 *      -> and <-> are removed first (laws 11 and 12). Every rewrite is
 *      printed as a numbered step with the name of the law.
 *   5. When no law applies the final equation is printed and the truth
 *      tables of the original and final equations are compared.
 *
 *  Concepts used: variables, loops, functions, strings, arrays, enum,
 *  classes (OOP), array-based stacks, binary trees and recursion.
 *
 *  Input symbols (ASCII or Unicode can be typed):
 *      NOT : ~  !  ¬         AND : &  ^  ∧        OR : |  +  ∨
 *      IMPLIES : ->  =>  →   IFF : <->  <=>  ↔    constants : T  F
 * =====================================================================
 * 
 * 
 * Name: Zeeshan Ali 
 * Roll no. : 25F-0668
 */

#include <iostream>
#include <string>
#include <cstdlib>
using namespace std;

/* ------------------------- project limits ------------------------- */
const int MIN_TOKENS = 10;     // minimum tokens (parentheses not counted)
const int MAX_TOKENS = 20;     // maximum tokens (parentheses not counted)
const int MAX_VARIABLES = 4;   // maximum distinct variables
const int MAX_STEPS = 200;     // safety limit, so the program ALWAYS stops
const int MAX_NODES = 300;     // safety limit on the size of the tree
const int CAPACITY = 200;      // size of the token array and the stacks
const int LIST_SIZE = 1000;    // size of the member lists used by the laws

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

Node* copyTree(Node* n)
{
    if (n == NULL) return NULL;
    Node* c = newLeaf(n->type, n->letter);
    c->left = copyTree(n->left);
    c->right = copyTree(n->right);
    return c;
}

void deleteTree(Node* n)
{
    if (n == NULL) return;
    deleteTree(n->left);
    deleteTree(n->right);
    delete n;
}

int countNodes(Node* n)
{
    if (n == NULL) return 0;
    return 1 + countNodes(n->left) + countNodes(n->right);
}

// true if the two trees have exactly the same shape and labels
bool sameTree(Node* a, Node* b)
{
    if (a == NULL && b == NULL) return true;
    if (a == NULL || b == NULL) return false;
    if (a->type != b->type) return false;
    if (a->type == VAR && a->letter != b->letter) return false;
    return sameTree(a->left, b->left) && sameTree(a->right, b->right);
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
    bool validate(const string& input, bool useProjectLimits);
    int countTokens();             // variables + constants + operators
    int countDistinctVariables();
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
            errorMessage = "Rejected: the equation is far too long.";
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
                errorMessage = "Rejected: unknown symbol \"" + word + "\".";
                return false;
            }
            if (word.length() > 1) {
                errorMessage = "Rejected: variable \"" + word + "\" is longer than 1 character.";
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
            errorMessage = "Rejected: unknown symbol '" + s.substr(i, size) + "'.";
            return false;
        }
        tokens[tokenCount++] = t;
    }

    if (tokenCount == 0) {
        errorMessage = "Rejected: the equation is empty.";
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
                errorMessage = "Rejected: unbalanced parentheses (a ')' has no matching '(').";
                return false;
            }
        }
    }
    if (depth != 0) {
        errorMessage = "Rejected: unbalanced parentheses (" + intToStr(depth) + " '(' not closed).";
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
                    errorMessage = "Rejected: two operators in a row ('" + tokens[k - 1].text +
                                   "' followed by '" + tokens[k].text + "').";
                else
                    errorMessage = "Rejected: missing operand before '" + tokens[k].text + "'.";
                return false;
            }
            else {   // ')'
                if (k > 0 && tokens[k - 1].type == LEFT_PAREN)
                    errorMessage = "Rejected: empty parentheses '()'.";
                else
                    errorMessage = "Rejected: missing operand before ')'.";
                return false;
            }
        } else {
            if (isBinary(s)) expectOperand = true;
            else if (s == RIGHT_PAREN) { /* fine */ }
            else {
                errorMessage = "Rejected: missing operator between '" + tokens[k - 1].text +
                               "' and '" + tokens[k].text + "'.";
                return false;
            }
        }
    }
    if (expectOperand) {
        errorMessage = "Rejected: missing operand at the end of the equation.";
        return false;
    }
    return true;
}

int EquationReader::countTokens()
{
    int count = 0;
    for (int k = 0; k < tokenCount; k++)
        if (tokens[k].type != LEFT_PAREN && tokens[k].type != RIGHT_PAREN) count++;
    return count;
}

int EquationReader::countDistinctVariables()
{
    bool seen[128] = { false };
    int count = 0;
    for (int k = 0; k < tokenCount; k++)
        if (tokens[k].type == VAR && !seen[(int)tokens[k].letter]) {
            seen[(int)tokens[k].letter] = true;
            count++;
        }
    return count;
}

// useProjectLimits = true  -> also check 4 variables and 10..20 tokens
bool EquationReader::validate(const string& input, bool useProjectLimits)
{
    if (!tokenize(input)) return false;
    if (!checkSyntax()) return false;
    if (!useProjectLimits) return true;

    if (countDistinctVariables() > MAX_VARIABLES) {
        errorMessage = "Rejected: more than 4 distinct variables.";
        return false;
    }
    int n = countTokens();
    if (n < MIN_TOKENS) {
        errorMessage = "Rejected: equation has " + intToStr(n) + " tokens (minimum is 10).";
        return false;
    }
    if (n > MAX_TOKENS) {
        errorMessage = "Rejected: equation has " + intToStr(n) + " tokens (maximum is 20).";
        return false;
    }
    return true;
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
 *        Helpers for chains such as  a ∧ b ∧ c   or   a ∨ b ∨ c
 *  (a chain = all operands joined by the same operator)
 * =================================================================== */
Symbol opposite(Symbol op) { return (op == AND_OP) ? OR_OP : AND_OP; }

// puts every member of the chain into list[]
void collectMembers(Node* n, Symbol op, Node* list[], int& count)
{
    if (n->type == op) {
        collectMembers(n->left, op, list, count);
        collectMembers(n->right, op, list, count);
    } else if (count < LIST_SIZE) {
        list[count++] = n;
    }
}

// the chain node whose direct child is 'target'
Node* findParent(Node* chain, Symbol op, Node* target)
{
    if (chain == NULL || chain->type != op) return NULL;
    if (chain->left == target || chain->right == target) return chain;
    Node* p = findParent(chain->left, op, target);
    if (p != NULL) return p;
    return findParent(chain->right, op, target);
}

// true if a and b are the two children of the same node (no reordering needed)
bool directPair(Node* chain, Symbol op, Node* a, Node* b)
{
    Node* p = findParent(chain, op, b);
    return p != NULL && ((p->left == a && p->right == b) || (p->left == b && p->right == a));
}

// deletes member 'target' from the chain (its sibling takes its place)
bool removeMember(Node*& chain, Symbol op, Node* target)
{
    if (chain->type != op) return false;
    if (chain->left == target) {
        Node* keep = chain->right;
        deleteTree(chain->left);
        delete chain;
        chain = keep;
        return true;
    }
    if (chain->right == target) {
        Node* keep = chain->left;
        deleteTree(chain->right);
        delete chain;
        chain = keep;
        return true;
    }
    if (removeMember(chain->left, op, target)) return true;
    return removeMember(chain->right, op, target);
}

// replaces member 'target' of the chain with 'replacement'
bool replaceMember(Node*& chain, Symbol op, Node* target, Node* replacement)
{
    if (chain == target) {
        deleteTree(chain);
        chain = replacement;
        return true;
    }
    if (chain->type != op) return false;
    if (replaceMember(chain->left, op, target, replacement)) return true;
    return replaceMember(chain->right, op, target, replacement);
}

// true if one is the negation of the other, e.g. p and ¬p
bool complementOf(Node* a, Node* b)
{
    return (a->type == NOT_OP && sameTree(a->left, b)) ||
           (b->type == NOT_OP && sameTree(b->left, a));
}

// order used by the Commutative law: constants, literals (p, ¬p, q ...), others
int rankOf(Node* n)
{
    if (n->type == TRUE_CONST || n->type == FALSE_CONST) return 0;
    if (n->type == VAR) return 1;
    if (n->type == NOT_OP && n->left->type == VAR) return 1;
    return 2;
}

int compareNodes(Node* a, Node* b)
{
    int ra = rankOf(a), rb = rankOf(b);
    if (ra != rb) return ra - rb;
    if (ra == 0) {
        if (a->type == b->type) return 0;
        return (a->type == TRUE_CONST) ? -1 : 1;
    }
    if (ra == 1) {
        char la = (a->type == VAR) ? a->letter : a->left->letter;
        char lb = (b->type == VAR) ? b->letter : b->left->letter;
        if (la != lb) return la - lb;
        int na = (a->type == NOT_OP) ? 1 : 0;
        int nb = (b->type == NOT_OP) ? 1 : 0;
        return na - nb;                       // p comes before ¬p
    }
    string sa = treeToString(a), sb = treeToString(b);
    if (sa < sb) return -1;
    if (sa > sb) return 1;
    return 0;
}

/* ===================================================================
 *                 Simplifier : applies the 13 logic laws
 * -------------------------------------------------------------------
 *  Phase 1 (deepest arrow first):  12 Biconditional,
 *                                   13 Contrapositive (only for ¬a → ¬b),
 *                                   11 Conditional
 *  Phase 2 fixed priority order (first law that applies anywhere):
 *     Double Negation, Negation of constants, De Morgan, Identity,
 *     Domination, Negation (complement), Idempotent, Absorption,
 *     Distributive (expand), Distributive (factor), Associative,
 *     Commutative
 * =================================================================== */
enum Law { L_DOUBLE_NEG, L_NEG_CONST, L_DE_MORGAN, L_IDENTITY, L_DOMINATION,
           L_COMPLEMENT, L_IDEMPOTENT, L_ABSORPTION, L_DISTRIBUTE, L_FACTOR,
           L_ASSOCIATIVE, L_COMMUTATIVE, LAW_COUNT };

class Simplifier {
private:
    Node* root;
    int stepNumber;
    string lawUsed;        // name of the law used in the current step

    bool removeArrows(Node*& n);
    bool searchTree(int law, Node*& n);
    bool tryLaw(int law, Node*& n);

    bool doubleNegation(Node*& n);
    bool negationOfConstant(Node*& n);
    bool deMorgan(Node*& n);
    bool identity(Node*& n);
    bool domination(Node*& n);
    bool complement(Node*& n);
    bool idempotent(Node*& n);
    bool absorption(Node*& n);
    bool distribute(Node*& n);
    bool factor(Node*& n);
    bool associative(Node*& n);
    bool commutative(Node*& n);

    void printStep();
    bool limitReached();

public:
    Simplifier(Node* start) { root = start; stepNumber = 0; }
    ~Simplifier() { deleteTree(root); }
    void run();
    Node* getResult() { return root; }
};

void Simplifier::printStep()
{
    stepNumber++;
    cout << "Step " << stepNumber << ": " << treeToString(root)
         << "      [" << lawUsed << "]" << endl;
}

bool Simplifier::limitReached()
{
    return stepNumber >= MAX_STEPS || countNodes(root) > MAX_NODES;
}

void Simplifier::run()
{
    bool stopped = false;

    // ---------- Phase 1 : remove <-> and -> ----------
    while (true) {
        if (limitReached()) { stopped = true; break; }
        if (!removeArrows(root)) break;
        printStep();
    }

    // ---------- Phase 2 : the other laws in fixed order ----------
    while (!stopped) {
        if (limitReached()) { stopped = true; break; }
        bool changed = false;
        for (int law = 0; law < LAW_COUNT && !changed; law++)
            changed = searchTree(law, root);
        if (!changed) break;                // no law applies -> finished
        printStep();
    }

    if (stepNumber == 0)
        cout << "(No law applies - the equation is already in its simplest form.)" << endl;
    if (stopped)
        cout << "(Safety limit reached - simplification stopped here.)" << endl;
}

// Post-order search, so the deepest arrow is removed first
bool Simplifier::removeArrows(Node*& n)
{
    if (n == NULL) return false;
    if (removeArrows(n->left)) return true;
    if (removeArrows(n->right)) return true;

    if (n->type == IFF_OP) {
        // p <-> q  ==  (p -> q) ∧ (q -> p)
        Node* p = n->left;
        Node* q = n->right;
        n->left  = newNode(IMP_OP, p, q);
        n->right = newNode(IMP_OP, copyTree(q), copyTree(p));
        n->type = AND_OP;
        lawUsed = "Biconditional Law";
        return true;
    }
    if (n->type == IMP_OP) {
        if (n->left->type == NOT_OP && n->right->type == NOT_OP) {
            // ¬a -> ¬b  ==  b -> a   (contrapositive, the two ¬¬ cancel)
            Node* notA = n->left;
            Node* notB = n->right;
            n->left = notB->left;
            n->right = notA->left;
            delete notA;
            delete notB;
            lawUsed = "Contrapositive Law (with Double Negation)";
            return true;
        }
        // p -> q  ==  ¬p ∨ q
        n->left = newNode(NOT_OP, n->left, NULL);
        n->type = OR_OP;
        lawUsed = "Conditional Law";
        return true;
    }
    return false;
}

// Pre-order search: tries the law on this node, then on the children
bool Simplifier::searchTree(int law, Node*& n)
{
    if (n == NULL) return false;
    if (tryLaw(law, n)) return true;
    if (searchTree(law, n->left)) return true;
    return searchTree(law, n->right);
}

bool Simplifier::tryLaw(int law, Node*& n)
{
    switch (law) {
        case L_DOUBLE_NEG:  return doubleNegation(n);
        case L_NEG_CONST:   return negationOfConstant(n);
        case L_DE_MORGAN:   return deMorgan(n);
        case L_IDENTITY:    return identity(n);
        case L_DOMINATION:  return domination(n);
        case L_COMPLEMENT:  return complement(n);
        case L_IDEMPOTENT:  return idempotent(n);
        case L_ABSORPTION:  return absorption(n);
        case L_DISTRIBUTE:  return distribute(n);
        case L_FACTOR:      return factor(n);
        case L_ASSOCIATIVE: return associative(n);
        case L_COMMUTATIVE: return commutative(n);
    }
    return false;
}

// Law 4 :  ¬(¬p) == p
bool Simplifier::doubleNegation(Node*& n)
{
    if (n->type != NOT_OP || n->left->type != NOT_OP) return false;
    Node* inner = n->left->left;
    delete n->left;
    delete n;
    n = inner;
    lawUsed = "Double Negation Law";
    return true;
}

// ¬T == F  and  ¬F == T
bool Simplifier::negationOfConstant(Node*& n)
{
    if (n->type != NOT_OP) return false;
    if (n->left->type != TRUE_CONST && n->left->type != FALSE_CONST) return false;
    Symbol result = (n->left->type == TRUE_CONST) ? FALSE_CONST : TRUE_CONST;
    deleteTree(n);
    n = newLeaf(result, ' ');
    lawUsed = "Negation Law (" + symbolText(NOT_OP) + "T = F, " + symbolText(NOT_OP) + "F = T)";
    return true;
}

// Law 9 :  ¬(p ∧ q) == ¬p ∨ ¬q ,  ¬(p ∨ q) == ¬p ∧ ¬q
bool Simplifier::deMorgan(Node*& n)
{
    if (n->type != NOT_OP) return false;
    Node* inner = n->left;
    if (inner->type != AND_OP && inner->type != OR_OP) return false;
    Node* a = newNode(NOT_OP, inner->left, NULL);
    Node* b = newNode(NOT_OP, inner->right, NULL);
    Symbol flipped = opposite(inner->type);
    delete inner;
    delete n;
    n = newNode(flipped, a, b);
    lawUsed = "De Morgan's Law";
    return true;
}

// Law 1 :  p ∧ T == p ,  p ∨ F == p
bool Simplifier::identity(Node*& n)
{
    Symbol neutral;
    if (n->type == AND_OP) neutral = TRUE_CONST;
    else if (n->type == OR_OP) neutral = FALSE_CONST;
    else return false;

    Node* keep;
    if (n->right->type == neutral) { keep = n->left;  deleteTree(n->right); }
    else if (n->left->type == neutral) { keep = n->right; deleteTree(n->left); }
    else return false;
    delete n;
    n = keep;
    lawUsed = "Identity Law";
    return true;
}

// Law 2 :  p ∨ T == T ,  p ∧ F == F
bool Simplifier::domination(Node*& n)
{
    Symbol dominant;
    if (n->type == OR_OP) dominant = TRUE_CONST;
    else if (n->type == AND_OP) dominant = FALSE_CONST;
    else return false;

    if (n->left->type != dominant && n->right->type != dominant) return false;
    deleteTree(n);
    n = newLeaf(dominant, ' ');
    lawUsed = "Domination Law";
    return true;
}

// Law 5 :  p ∨ ¬p == T ,  p ∧ ¬p == F   (pair may be anywhere in a chain)
bool Simplifier::complement(Node*& n)
{
    if (n->type != AND_OP && n->type != OR_OP) return false;
    Symbol op = n->type;
    Node* list[LIST_SIZE];
    int count = 0;
    collectMembers(n, op, list, count);

    for (int i = 0; i < count; i++)
        for (int j = i + 1; j < count; j++)
            if (complementOf(list[i], list[j])) {
                bool direct = directPair(n, op, list[i], list[j]);
                Symbol result = (op == AND_OP) ? FALSE_CONST : TRUE_CONST;
                removeMember(n, op, list[j]);
                replaceMember(n, op, list[i], newLeaf(result, ' '));
                lawUsed = direct ? "Negation Law" : "Negation Law (using Commutative & Associative)";
                return true;
            }
    return false;
}

// Law 3 :  p ∨ p == p ,  p ∧ p == p   (copies may be anywhere in a chain)
bool Simplifier::idempotent(Node*& n)
{
    if (n->type != AND_OP && n->type != OR_OP) return false;
    Symbol op = n->type;
    Node* list[LIST_SIZE];
    int count = 0;
    collectMembers(n, op, list, count);

    for (int i = 0; i < count; i++)
        for (int j = i + 1; j < count; j++)
            if (sameTree(list[i], list[j])) {
                bool direct = directPair(n, op, list[i], list[j]);
                removeMember(n, op, list[j]);
                lawUsed = direct ? "Idempotent Law" : "Idempotent Law (using Commutative & Associative)";
                return true;
            }
    return false;
}

// Law 10 :  p ∨ (p ∧ q) == p ,  p ∧ (p ∨ q) == p
bool Simplifier::absorption(Node*& n)
{
    if (n->type != AND_OP && n->type != OR_OP) return false;
    Symbol op = n->type;
    Node* list[LIST_SIZE];
    int count = 0;
    collectMembers(n, op, list, count);

    for (int i = 0; i < count; i++)
        for (int j = 0; j < count; j++) {
            if (i == j || list[j]->type != opposite(op)) continue;
            Node* inner[LIST_SIZE];
            int innerCount = 0;
            collectMembers(list[j], opposite(op), inner, innerCount);
            for (int k = 0; k < innerCount; k++)
                if (sameTree(inner[k], list[i])) {
                    bool direct = directPair(n, op, list[i], list[j]);
                    removeMember(n, op, list[j]);
                    lawUsed = direct ? "Absorption Law" : "Absorption Law (using Commutative & Associative)";
                    return true;
                }
        }
    return false;
}

// Law 8 (expand) : p ∧ (q ∨ r) == (p ∧ q) ∨ (p ∧ r)
// used only when the bracket contains ¬p, so that a Negation law follows
bool Simplifier::distribute(Node*& n)
{
    if (n->type != AND_OP && n->type != OR_OP) return false;
    Symbol op = n->type;
    Symbol opp = opposite(op);

    for (int side = 0; side < 2; side++) {
        Node* x  = (side == 0) ? n->left : n->right;     // single part
        Node* br = (side == 0) ? n->right : n->left;     // bracket
        if (br->type != opp) continue;

        Node* list[LIST_SIZE];
        int count = 0;
        collectMembers(br, opp, list, count);
        bool found = false;
        for (int k = 0; k < count; k++)
            if (complementOf(x, list[k])) found = true;
        if (!found) continue;

        Node* first;
        Node* second;
        if (side == 0) {                 // x op (y opp z)
            first  = newNode(op, x, br->left);
            second = newNode(op, copyTree(x), br->right);
        } else {                         // (y opp z) op x
            first  = newNode(op, br->left, x);
            second = newNode(op, br->right, copyTree(x));
        }
        delete br;
        n->type = opp;
        n->left = first;
        n->right = second;
        lawUsed = "Distributive Law";
        return true;
    }

    // the single part and the bracket may also be far apart in a chain,
    // e.g.  (¬p ∨ q) ∧ (r ∧ p) : p is distributed over (¬p ∨ q)
    Node* list[LIST_SIZE];
    int count = 0;
    collectMembers(n, op, list, count);
    for (int i = 0; i < count; i++)
        for (int j = 0; j < count; j++) {
            if (i == j || list[j]->type != opp) continue;
            if (directPair(n, op, list[i], list[j])) continue;     // done above
            Node* inner[LIST_SIZE];
            int innerCount = 0;
            collectMembers(list[j], opp, inner, innerCount);
            bool found = false;
            for (int k = 0; k < innerCount; k++)
                if (complementOf(list[i], inner[k])) found = true;
            if (!found) continue;

            Node* x = list[i];
            Node* br = list[j];
            Node* result = newNode(opp, newNode(op, copyTree(x), br->left),
                                        newNode(op, copyTree(x), br->right));
            br->left = NULL;
            br->right = NULL;
            removeMember(n, op, x);
            replaceMember(n, op, br, result);
            lawUsed = "Distributive Law (using Commutative & Associative)";
            return true;
        }
    return false;
}

// Law 8 (factor) : (p ∧ q) ∨ (p ∧ r) == p ∧ (q ∨ r)
bool Simplifier::factor(Node*& n)
{
    if (n->type != AND_OP && n->type != OR_OP) return false;
    Symbol op = n->type;
    Symbol opp = opposite(op);
    if (n->left->type != opp || n->right->type != opp) return false;

    Node* a[LIST_SIZE];
    Node* b[LIST_SIZE];
    int ca = 0, cb = 0;
    collectMembers(n->left, opp, a, ca);
    collectMembers(n->right, opp, b, cb);

    for (int i = 0; i < ca; i++)
        for (int j = 0; j < cb; j++)
            if (sameTree(a[i], b[j])) {
                Node* common = copyTree(a[i]);
                removeMember(n->left, opp, a[i]);
                removeMember(n->right, opp, b[j]);
                Node* rest = newNode(op, n->left, n->right);
                n->type = opp;
                n->left = common;
                n->right = rest;
                lawUsed = "Distributive Law (factoring)";
                return true;
            }
    return false;
}

// Law 7 :  (p ∧ q) ∧ r == p ∧ (q ∧ r)   (same for ∨)
bool Simplifier::associative(Node*& n)
{
    if (n->type != AND_OP && n->type != OR_OP) return false;
    if (n->left->type != n->type) return false;
    Node* L = n->left;          // L = (p op q)
    n->left = L->left;          // p
    L->left = L->right;         // q
    L->right = n->right;        // r
    n->right = L;               // (q op r)
    lawUsed = "Associative Law";
    return true;
}

// Law 6 :  q ∨ p == p ∨ q   (puts the two operands in alphabetical order)
bool Simplifier::commutative(Node*& n)
{
    if (n->type != AND_OP && n->type != OR_OP) return false;
    if (n->left->type == n->type || n->right->type == n->type) return false;
    if (compareNodes(n->left, n->right) <= 0) return false;
    Node* temp = n->left;
    n->left = n->right;
    n->right = temp;
    lawUsed = "Commutative Law";
    return true;
}

/* ===================================================================
 *                       Truth table comparison
 * =================================================================== */
// puts the variables of the tree in alphabetical order into vars[]
int listVariables(Node* a, Node* b, char vars[])
{
    bool used[128] = { false };
    markVariables(a, used);
    if (b != NULL) markVariables(b, used);
    int count = 0;
    for (int c = 0; c < 128; c++)
        if (used[c]) vars[count++] = (char)c;
    return count;
}

bool sameTruthTable(Node* a, Node* b)
{
    char vars[128];
    int n = listVariables(a, b, vars);
    bool value[128] = { false };
    for (int row = 0; row < (1 << n); row++) {
        for (int k = 0; k < n; k++)
            value[(int)vars[k]] = ((row >> (n - 1 - k)) & 1) == 0;   // first row = all T
        if (evaluate(a, value) != evaluate(b, value)) return false;
    }
    return true;
}

void truthTableCheck(Node* original, Node* simplified)
{
    char vars[128];
    int n = listVariables(original, NULL, vars);
    bool value[128] = { false };
    bool allSame = true;

    cout << endl << "Truth tables of the original and the simplified equation:" << endl;
    for (int k = 0; k < n; k++) cout << " " << vars[k] << " |";
    cout << " Original | Simplified" << endl;
    for (int k = 0; k < n; k++) cout << "---+";
    cout << "----------+-----------" << endl;

    for (int row = 0; row < (1 << n); row++) {
        for (int k = 0; k < n; k++) {
            value[(int)vars[k]] = ((row >> (n - 1 - k)) & 1) == 0;   // first row = all T
            cout << " " << (value[(int)vars[k]] ? 'T' : 'F') << " |";
        }
        bool v1 = evaluate(original, value);
        bool v2 = evaluate(simplified, value);
        if (v1 != v2) allSame = false;
        cout << "    " << (v1 ? 'T' : 'F') << "     |     " << (v2 ? 'T' : 'F');
        if (v1 != v2) cout << "   <-- different";
        cout << endl;
    }
    cout << endl << "Truth-table check: " << (allSame ? "EQUIVALENT" : "NOT EQUIVALENT") << endl;
}

/* ===================================================================
 *                          Menu options
 * =================================================================== */
void simplifyEquation()
{
    string input;
    cout << "Enter equation: ";
    if (!getline(cin, input)) return;
    input = trim(input);

    EquationReader reader;
    if (!reader.validate(input, true)) {
        cout << reader.getError() << endl;
        return;
    }

    Node* original = reader.buildTree();
    cout << endl << "Original: " << input << endl;
    cout << "Read as : " << treeToString(original) << "   ("
         << reader.countTokens() << " tokens, "
         << reader.countDistinctVariables() << " variables)" << endl << endl;

    Simplifier simplifier(copyTree(original));
    simplifier.run();
    cout << endl << "Final: " << treeToString(simplifier.getResult()) << endl;

    truthTableCheck(original, simplifier.getResult());
    deleteTree(original);
}

// proves every form of the 13 laws with a truth table
void verifyLaws()
{
    const int FORMS = 22;
    string lawName[FORMS] = {
        "1  Identity", "1  Identity", "2  Domination", "2  Domination",
        "3  Idempotent", "3  Idempotent", "4  Double Negation",
        "5  Negation", "5  Negation", "6  Commutative", "6  Commutative",
        "7  Associative", "7  Associative", "8  Distributive", "8  Distributive",
        "9  De Morgan's", "9  De Morgan's", "10 Absorption", "10 Absorption",
        "11 Conditional", "12 Biconditional", "13 Contrapositive" };
    string leftSide[FORMS] = {
        "p & T", "p | F", "p | T", "p & F", "p | p", "p & p", "~(~p)",
        "p | ~p", "p & ~p", "p | q", "p & q", "(p | q) | r", "(p & q) & r",
        "p | (q & r)", "p & (q | r)", "~(p & q)", "~(p | q)",
        "p | (p & q)", "p & (p | q)", "p -> q", "p <-> q", "p -> q" };
    string rightSide[FORMS] = {
        "p", "p", "T", "F", "p", "p", "p",
        "T", "F", "q | p", "q & p", "p | (q | r)", "p & (q & r)",
        "(p | q) & (p | r)", "(p & q) | (p & r)", "~p | ~q", "~p & ~q",
        "p", "p", "~p | q", "(p -> q) & (q -> p)", "~q -> ~p" };

    string equiv = SHOW_UNICODE ? " \xE2\x89\xA1 " : " == ";
    cout << endl << "Verification of the 13 laws by truth tables" << endl;
    cout << "---------------------------------------------------------------" << endl;
    for (int i = 0; i < FORMS; i++) {
        EquationReader r1, r2;
        r1.validate(leftSide[i], false);
        r2.validate(rightSide[i], false);
        Node* a = r1.buildTree();
        Node* b = r2.buildTree();
        string form = treeToString(a) + equiv + treeToString(b);
        cout << lawName[i];
        for (int s = (int)lawName[i].length(); s < 20; s++) cout << ' ';
        cout << form;
        for (int s = displayWidth(form); s < 36; s++) cout << ' ';
        cout << (sameTruthTable(a, b) ? "holds (EQUIVALENT)" : "FAILS") << endl;
        deleteTree(a);
        deleteTree(b);
    }
}

int main()
{
#ifdef _WIN32
    if (SHOW_UNICODE) system("chcp 65001 > nul");   // lets Windows show ¬ ∧ ∨ → ↔
#endif
    cout << "=============================================================" << endl;
    cout << "  Q1 (a)  Propositional Logic - Simplification Using Laws" << endl;
    cout << "=============================================================" << endl;
    cout << "Type operators as:  NOT ~   AND &   OR |   IMPLIES ->   IFF <->" << endl;
    cout << "(Unicode symbols are accepted too.)  Constants: T and F" << endl;

    while (true) {
        cout << endl << "-------------------- MENU --------------------" << endl;
        cout << "1. Simplify a propositional equation" << endl;
        cout << "2. Verify all 13 laws with truth tables" << endl;
        cout << "0. Exit" << endl;
        cout << "Enter choice: ";

        string choice;
        if (!getline(cin, choice)) break;
        choice = trim(choice);

        if (choice == "1") simplifyEquation();
        else if (choice == "2") verifyLaws();
        else if (choice == "0") break;
        else cout << "Invalid choice, please enter 0, 1 or 2." << endl;
    }
    cout << endl << "Program ended." << endl;
    return 0;
}
