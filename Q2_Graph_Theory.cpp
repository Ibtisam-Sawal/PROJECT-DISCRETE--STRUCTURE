/*
 * =====================================================================
 *  Discrete Structures - Semester Project (Fall 2026)
 *  Question 2: Graph Theory (menu-driven program)
 * ---------------------------------------------------------------------
 *  Group members : MUHAMMAD IBTISAM SAWAL Roll No: 25F-0731
 *                  ZEESHAN ALI            Roll No: 25F-0668
 * ---------------------------------------------------------------------
 *  One graph is stored as an ADJACENCY MATRIX (1 = edge, 0 = no edge).
 *  Every part first examines the graph, then applies a modification in
 *  code and checks the result again.
 *
 *   Part (a)  BFS 2-colouring -> bipartite?  If not, show the odd cycle
 *             and subdivide one of its edges with a new vertex.
 *   Part (b)  Backtracking -> Hamiltonian circuit / path. If there is no
 *             circuit, add one edge (between the two sets, so the graph
 *             stays bipartite) that creates a circuit.
 *   Part (c)  Add weights, make the graph connected, sort the edges and
 *             run Kruskal's algorithm with Union-Find.
 *
 *  Concepts used: variables, loops, functions, strings, 2D arrays,
 *  classes (OOP), queue (circular array), recursion (backtracking),
 *  sorting (bubble sort) and the Union-Find (disjoint set) structure.
 * =====================================================================
 */

#include <iostream>
#include <string>
#include <cstdlib>
using namespace std;

const int MAX_V = 26;                    // maximum number of vertices
const int MAX_E = MAX_V * (MAX_V - 1) / 2;

/* --------------------------- input helpers --------------------------- */
string intToStr(int x)
{
    if (x == 0) return "0";
    string s = "";
    while (x > 0) { s = char('0' + x % 10) + s; x = x / 10; }
    return s;
}

string trim(const string& s)
{
    int start = 0, end = (int)s.length() - 1;
    while (start <= end && (s[start] == ' ' || s[start] == '\t' || s[start] == '\r')) start++;
    while (end >= start && (s[end] == ' ' || s[end] == '\t' || s[end] == '\r')) end--;
    return s.substr(start, end - start + 1);
}

string readLine(const string& prompt)
{
    string line;
    cout << prompt;
    if (!getline(cin, line)) {
        cout << endl << "(end of input)" << endl;
        exit(0);
    }
    return trim(line);
}

bool isNumber(const string& s)
{
    if (s.length() == 0) return false;
    for (int i = 0; i < (int)s.length(); i++)
        if (s[i] < '0' || s[i] > '9') return false;
    return true;
}

int readInt(const string& prompt, int low, int high)
{
    while (true) {
        string s = readLine(prompt);
        if (isNumber(s)) {
            int value = atoi(s.c_str());
            if (value >= low && value <= high) return value;
        }
        cout << "Please enter a whole number from " << low << " to " << high << "." << endl;
    }
}

// splits "A B" or "A-B" or "A,B" into two words
bool splitTwo(const string& s, string& first, string& second)
{
    string words[3];
    int count = 0;
    string current = "";
    for (int i = 0; i <= (int)s.length(); i++) {
        char c = (i < (int)s.length()) ? s[i] : ' ';
        if (c == ' ' || c == '-' || c == ',' || c == '\t') {
            if (current != "") {
                if (count < 3) words[count] = current;
                count++;
                current = "";
            }
        } else {
            current += c;
        }
    }
    if (count != 2) return false;
    first = words[0];
    second = words[1];
    return true;
}

/* -------------------- Queue (circular array) for BFS -------------------- */
class Queue {
private:
    int items[MAX_V];
    int front, rear, count;
public:
    Queue() { front = 0; rear = -1; count = 0; }
    void enqueue(int x) { rear = (rear + 1) % MAX_V; items[rear] = x; count++; }
    int dequeue() { int x = items[front]; front = (front + 1) % MAX_V; count--; return x; }
    bool isEmpty() { return count == 0; }
};

/* -------------------- Union-Find (disjoint sets) for Kruskal -------------------- */
class UnionFind {
private:
    int parent[MAX_V];
    int rankOf[MAX_V];
public:
    UnionFind(int n)
    {
        for (int i = 0; i < n; i++) { parent[i] = i; rankOf[i] = 0; }
    }
    int find(int x)                       // with path compression
    {
        if (parent[x] != x) parent[x] = find(parent[x]);
        return parent[x];
    }
    bool unite(int a, int b)              // false if already in the same set
    {
        int ra = find(a), rb = find(b);
        if (ra == rb) return false;
        if (rankOf[ra] < rankOf[rb]) parent[ra] = rb;
        else if (rankOf[ra] > rankOf[rb]) parent[rb] = ra;
        else { parent[rb] = ra; rankOf[ra]++; }
        return true;
    }
};

struct Edge {
    int u, v, w;
};

/* ===================================================================
 *                             Graph class
 * =================================================================== */
class Graph {
private:
    int n;                          // number of vertices
    string name[MAX_V];             // vertex names
    int adj[MAX_V][MAX_V];          // adjacency matrix
    int weight[MAX_V][MAX_V];       // edge weights (Part c)
    int color[MAX_V];               // 0 / 1 after BFS 2-colouring

    // helpers
    string edgeName(int a, int b) { return name[a] + "-" + name[b]; }
    int componentLabels(int comp[]);
    bool reachable(int from, int to);
    void colourAllComponents();

    // Part (a)
    bool bfsTwoColour(int parent[], int level[], int comp[], int& badU, int& badV);
    int extractOddCycle(int parent[], int level[], int badU, int badV, int cycle[]);
    string newVertexName();
    bool isBipartite();
    void showSets();

    // Part (b)
    bool hamiltonian(int path[], bool used[], int pos, bool needCircuit);
    bool findCircuit(int path[]);
    bool findPath(int path[]);
    void printPath(int path[], bool circuit);

    // Part (c)
    int lookupWeight(int a, int b);

public:
    Graph();
    void clear();
    int addVertex(const string& vertexName);
    int findVertex(const string& vertexName);
    void addEdge(int a, int b)    { adj[a][b] = adj[b][a] = 1; }
    void removeEdge(int a, int b) { adj[a][b] = adj[b][a] = 0; weight[a][b] = weight[b][a] = 0; }
    int vertexCount() { return n; }
    int edgeCount();
    int degree(int v);
    void showMatrix();

    void partA();
    void partB();
    void partC();
};

Graph::Graph() { clear(); }

void Graph::clear()
{
    n = 0;
    for (int i = 0; i < MAX_V; i++) {
        color[i] = -1;
        for (int j = 0; j < MAX_V; j++) { adj[i][j] = 0; weight[i][j] = 0; }
    }
}

int Graph::addVertex(const string& vertexName)
{
    if (n >= MAX_V) return -1;
    name[n] = vertexName;
    return n++;
}

int Graph::findVertex(const string& vertexName)
{
    for (int i = 0; i < n; i++)
        if (name[i] == vertexName) return i;
    return -1;
}

int Graph::edgeCount()
{
    int count = 0;
    for (int i = 0; i < n; i++)
        for (int j = i + 1; j < n; j++)
            count += adj[i][j];
    return count;
}

int Graph::degree(int v)
{
    int d = 0;
    for (int j = 0; j < n; j++) d += adj[v][j];
    return d;
}

void Graph::showMatrix()
{
    cout << endl << "Adjacency matrix (" << n << " vertices, " << edgeCount() << " edges):" << endl;
    cout << "      ";
    for (int j = 0; j < n; j++) {
        cout << name[j];
        for (int s = (int)name[j].length(); s < 4; s++) cout << ' ';
    }
    cout << endl;
    for (int i = 0; i < n; i++) {
        cout << "  " << name[i];
        for (int s = (int)name[i].length(); s < 4; s++) cout << ' ';
        for (int j = 0; j < n; j++) cout << adj[i][j] << "   ";
        cout << endl;
    }
}

// gives every vertex a component number, returns the number of components
int Graph::componentLabels(int comp[])
{
    for (int i = 0; i < n; i++) comp[i] = -1;
    int count = 0;
    for (int s = 0; s < n; s++) {
        if (comp[s] != -1) continue;
        Queue q;
        q.enqueue(s);
        comp[s] = count;
        while (!q.isEmpty()) {
            int u = q.dequeue();
            for (int v = 0; v < n; v++)
                if (adj[u][v] == 1 && comp[v] == -1) { comp[v] = count; q.enqueue(v); }
        }
        count++;
    }
    return count;
}

bool Graph::reachable(int from, int to)
{
    bool visited[MAX_V] = { false };
    Queue q;
    q.enqueue(from);
    visited[from] = true;
    while (!q.isEmpty()) {
        int u = q.dequeue();
        if (u == to) return true;
        for (int v = 0; v < n; v++)
            if (adj[u][v] == 1 && !visited[v]) { visited[v] = true; q.enqueue(v); }
    }
    return false;
}

/* ===================================================================
 *               PART (a) : bipartite check and repair
 * =================================================================== */
// BFS 2-colouring of every component. Returns false at the first edge
// whose two ends get the same colour (badU, badV).
bool Graph::bfsTwoColour(int parent[], int level[], int comp[], int& badU, int& badV)
{
    for (int i = 0; i < n; i++) { color[i] = -1; parent[i] = -1; level[i] = 0; comp[i] = -1; }
    int components = 0;

    for (int start = 0; start < n; start++) {
        if (color[start] != -1) continue;          // already coloured
        color[start] = 0;
        comp[start] = components;
        Queue q;
        q.enqueue(start);
        while (!q.isEmpty()) {
            int u = q.dequeue();
            for (int v = 0; v < n; v++) {
                if (adj[u][v] == 0) continue;
                if (color[v] == -1) {
                    color[v] = 1 - color[u];
                    parent[v] = u;
                    level[v] = level[u] + 1;
                    comp[v] = components;
                    q.enqueue(v);
                } else if (color[v] == color[u]) {
                    badU = u;
                    badV = v;
                    return false;
                }
            }
        }
        components++;
    }
    return true;
}

bool Graph::isBipartite()
{
    int parent[MAX_V], level[MAX_V], comp[MAX_V], u, v;
    return bfsTwoColour(parent, level, comp, u, v);
}

// colours every vertex even if the graph is not bipartite (used in Part c)
void Graph::colourAllComponents()
{
    for (int i = 0; i < n; i++) color[i] = -1;
    for (int start = 0; start < n; start++) {
        if (color[start] != -1) continue;
        color[start] = 0;
        Queue q;
        q.enqueue(start);
        while (!q.isEmpty()) {
            int u = q.dequeue();
            for (int v = 0; v < n; v++)
                if (adj[u][v] == 1 && color[v] == -1) { color[v] = 1 - color[u]; q.enqueue(v); }
        }
    }
}

// Odd cycle = path from the common ancestor down to badU, the edge
// badU-badV, and the path from badV back up to the common ancestor.
int Graph::extractOddCycle(int parent[], int level[], int badU, int badV, int cycle[])
{
    int pathU[MAX_V], pathV[MAX_V];
    int lu = 0, lv = 0;
    int a = badU, b = badV;
    while (level[a] > level[b]) { pathU[lu++] = a; a = parent[a]; }
    while (level[b] > level[a]) { pathV[lv++] = b; b = parent[b]; }
    while (a != b) {
        pathU[lu++] = a; a = parent[a];
        pathV[lv++] = b; b = parent[b];
    }
    int len = 0;
    cycle[len++] = a;                                  // common ancestor
    for (int i = lu - 1; i >= 0; i--) cycle[len++] = pathU[i];
    for (int i = 0; i < lv; i++) cycle[len++] = pathV[i];
    return len;
}

// first single capital letter that is not used yet (A..G used -> H)
string Graph::newVertexName()
{
    for (char c = 'A'; c <= 'Z'; c++) {
        string candidate(1, c);
        if (findVertex(candidate) == -1) return candidate;
    }
    return "V" + intToStr(n + 1);
}

void Graph::showSets()
{
    cout << "Set 1 = {";
    bool first = true;
    for (int i = 0; i < n; i++)
        if (color[i] == 0) { cout << (first ? "" : ", ") << name[i]; first = false; }
    cout << "}" << endl << "Set 2 = {";
    first = true;
    for (int i = 0; i < n; i++)
        if (color[i] == 1) { cout << (first ? "" : ", ") << name[i]; first = false; }
    cout << "}" << endl;
}

void Graph::partA()
{
    cout << endl << "================ PART (a) : BIPARTITE CHECK ================" << endl;
    showMatrix();

    int parent[MAX_V], level[MAX_V], comp[MAX_V];
    int badU = -1, badV = -1;
    int round = 1;

    while (true) {
        cout << endl << "BFS 2-colouring, round " << round << " (every component is checked):" << endl;
        bool ok = bfsTwoColour(parent, level, comp, badU, badV);

        if (ok) {
            int components = 0;
            for (int i = 0; i < n; i++) if (comp[i] + 1 > components) components = comp[i] + 1;
            cout << "Components checked: " << components << endl;
            cout << "Result: the graph IS bipartite. The two disjoint vertex sets are:" << endl;
            showSets();
            return;
        }

        cout << "Edge " << edgeName(badU, badV) << " joins two vertices of the SAME colour." << endl;
        cout << "Result: the graph is NOT bipartite." << endl;

        int cycle[MAX_V + 1];
        int len = extractOddCycle(parent, level, badU, badV, cycle);
        cout << "Odd cycle that prevents it (length " << len << "): ";
        for (int i = 0; i < len; i++) cout << name[cycle[i]] << " - ";
        cout << name[cycle[0]] << endl;

        // Modification: subdivide the edge that closes the cycle
        int x = cycle[0], y = cycle[len - 1];
        if (n < MAX_V) {
            string h = newVertexName();
            int newV = addVertex(h);
            removeEdge(x, y);
            addEdge(x, newV);
            addEdge(newV, y);
            cout << endl << "Modification: subdivide edge " << edgeName(x, y) << " with a new vertex "
                 << h << " (remove " << edgeName(x, y) << ", add " << edgeName(x, newV)
                 << " and " << edgeName(newV, y) << ")." << endl;
            cout << "The odd cycle becomes one edge longer, so its length is now even." << endl;
        } else {
            removeEdge(x, y);
            cout << endl << "Modification: no room for a new vertex, so edge "
                 << edgeName(x, y) << " is removed." << endl;
        }
        showMatrix();
        round++;
    }
}

/* ===================================================================
 *          PART (b) : Hamiltonian circuit / path (backtracking)
 * =================================================================== */
bool Graph::hamiltonian(int path[], bool used[], int pos, bool needCircuit)
{
    if (pos == n) {
        if (!needCircuit) return true;
        return adj[path[pos - 1]][path[0]] == 1;      // back to the start?
    }
    for (int v = 0; v < n; v++) {
        if (!used[v] && adj[path[pos - 1]][v] == 1) {
            path[pos] = v;
            used[v] = true;
            if (hamiltonian(path, used, pos + 1, needCircuit)) return true;
            used[v] = false;                            // backtrack
        }
    }
    return false;
}

bool Graph::findCircuit(int path[])
{
    if (n < 3) return false;
    bool used[MAX_V] = { false };
    path[0] = 0;
    used[0] = true;
    return hamiltonian(path, used, 1, true);
}

bool Graph::findPath(int path[])
{
    for (int start = 0; start < n; start++) {
        bool used[MAX_V] = { false };
        path[0] = start;
        used[start] = true;
        if (hamiltonian(path, used, 1, false)) return true;
    }
    return false;
}

void Graph::printPath(int path[], bool circuit)
{
    cout << "{";
    for (int i = 0; i < n; i++) cout << (i > 0 ? ", " : "") << name[path[i]];
    if (circuit) cout << ", " << name[path[0]];
    cout << "}" << endl;
}

void Graph::partB()
{
    cout << endl << "================ PART (b) : HAMILTONIAN GRAPH ================" << endl;
    if (!isBipartite()) {
        cout << "The graph is not bipartite yet, so Part (a) is run first." << endl;
        partA();
    }
    cout << endl << "Starting graph: " << n << " vertices, " << edgeCount() << " edges (bipartite)." << endl;
    isBipartite();
    showSets();

    int path[MAX_V];
    cout << endl << "Step 1: searching for a Hamiltonian circuit and path (backtracking)" << endl;
    bool hasCircuit = findCircuit(path);
    if (hasCircuit) {
        cout << "Hamiltonian circuit found: ";
        printPath(path, true);
        cout << "The graph is already Hamiltonian, no modification is needed." << endl;
        return;
    }
    cout << "Hamiltonian circuit: NONE" << endl;
    if (findPath(path)) {
        cout << "Hamiltonian path   : ";
        printPath(path, false);
    } else {
        cout << "Hamiltonian path   : NONE" << endl;
    }

    // why there is no circuit
    cout << endl << "Step 2: reason why there is no circuit" << endl;
    bool anyReason = false;
    for (int i = 0; i < n; i++)
        for (int j = i + 1; j < n; j++)
            if (adj[i][j] == 1) {
                removeEdge(i, j);
                bool stillConnected = reachable(i, j);
                addEdge(i, j);
                if (!stillConnected) {
                    cout << "  " << edgeName(i, j) << " is a BRIDGE: a circuit would have to cross it twice." << endl;
                    anyReason = true;
                }
            }
    cout << "  Vertices of degree 2 (both of their edges are forced in a circuit): ";
    for (int i = 0; i < n; i++) if (degree(i) == 2) cout << name[i] << " ";
    cout << endl;
    for (int i = 0; i < n; i++)
        if (degree(i) < 2) { cout << "  " << name[i] << " has degree " << degree(i) << " (needs at least 2)." << endl; anyReason = true; }
    if (!anyReason) cout << "  (backtracking tried every possible order)" << endl;

    // try every missing edge between the two sets
    cout << endl << "Step 3: modification - edges between Set 1 and Set 2 that create a circuit:" << endl;
    int candA[MAX_E], candB[MAX_E], count = 0;
    for (int i = 0; i < n; i++)
        for (int j = i + 1; j < n; j++)
            if (adj[i][j] == 0 && color[i] != color[j]) {
                addEdge(i, j);
                int test[MAX_V];
                if (findCircuit(test)) { candA[count] = i; candB[count] = j; count++; }
                removeEdge(i, j);
            }
    if (count == 0) {
        cout << "  No single edge can create a Hamiltonian circuit in this graph." << endl;
        return;
    }
    for (int k = 0; k < count; k++)
        cout << "  " << k + 1 << ". " << edgeName(candA[k], candB[k]) << endl;
    int pick = readInt("Choose the edge to add (number): ", 1, count) - 1;

    int a = candA[pick], b = candB[pick];
    addEdge(a, b);
    cout << "Added edge " << edgeName(a, b) << " (" << name[a] << " and " << name[b]
         << " are in different sets, so the graph stays bipartite)." << endl;
    showMatrix();

    cout << endl << "Step 4: re-check" << endl;
    if (findCircuit(path)) {
        cout << "Hamiltonian circuit: ";
        printPath(path, true);
    }
    if (isBipartite()) {
        cout << "Bipartite check after the modification: still BIPARTITE" << endl;
        showSets();
    } else {
        cout << "Bipartite check after the modification: NOT bipartite" << endl;
    }
}

/* ===================================================================
 *            PART (c) : make the graph Kruskal-ready, find MST
 * =================================================================== */
// weights given in the project (both test graphs)
int Graph::lookupWeight(int a, int b)
{
    const int K = 15;
    string from[K] = { "A", "A", "B", "C", "D", "E", "F", "E", "H", "F",
                       "S1", "S1", "S2", "S3", "S3" };
    string to[K]   = { "B", "C", "D", "D", "E", "F", "G", "H", "G", "C",
                       "C1", "C2", "C2", "C3", "C4" };
    int w[K]       = { 4, 6, 5, 3, 8, 2, 7, 3, 4, 9, 2, 4, 1, 3, 5 };
    for (int k = 0; k < K; k++)
        if ((name[a] == from[k] && name[b] == to[k]) || (name[a] == to[k] && name[b] == from[k]))
            return w[k];
    return 0;
}

void Graph::partC()
{
    cout << endl << "================ PART (c) : KRUSKAL'S ALGORITHM ================" << endl;
    if (n < 2) { cout << "The graph needs at least 2 vertices." << endl; return; }

    // ---- 1. weights ----
    cout << endl << "Requirement 1: weighted - give every edge a positive weight" << endl;
    string answer = readLine("Use the weights from the project table? (y/n): ");
    bool useTable = (answer == "y" || answer == "Y");
    for (int i = 0; i < n; i++)
        for (int j = i + 1; j < n; j++)
            if (adj[i][j] == 1) {
                int w = useTable ? lookupWeight(i, j) : 0;
                if (w == 0) w = readInt("  Weight of edge " + edgeName(i, j) + ": ", 1, 1000);
                weight[i][j] = weight[j][i] = w;
            }
    for (int i = 0; i < n; i++)
        for (int j = i + 1; j < n; j++)
            if (adj[i][j] == 1) cout << "  " << edgeName(i, j) << " = " << weight[i][j] << endl;

    // ---- 2. undirected ----
    bool symmetric = true;
    for (int i = 0; i < n; i++)
        for (int j = 0; j < n; j++)
            if (adj[i][j] != adj[j][i]) symmetric = false;
    cout << endl << "Requirement 2: undirected - adjacency matrix is "
         << (symmetric ? "symmetric, so the graph is undirected." : "NOT symmetric!") << endl;

    // ---- 3. connected ----
    cout << endl << "Requirement 3: connected" << endl;
    int comp[MAX_V];
    int components = componentLabels(comp);
    cout << "  Number of components: " << components << endl;
    if (components > 1) {
        for (int c = 0; c < components; c++) {
            cout << "  Component " << c + 1 << ": {";
            bool first = true;
            for (int i = 0; i < n; i++)
                if (comp[i] == c) { cout << (first ? "" : ", ") << name[i]; first = false; }
            cout << "}" << endl;
        }
        cout << "  The graph is disconnected, so no spanning tree exists yet." << endl;
    } else {
        cout << "  The graph is connected." << endl;
    }
    while (components > 1) {
        colourAllComponents();
        // join component 0 with another component: choose the pair with the
        // smallest degrees, preferring different colours (keeps it bipartite)
        int bestA = -1, bestB = -1, bestScore = 100000;
        for (int i = 0; i < n; i++)
            for (int j = 0; j < n; j++)
                if (comp[i] == 0 && comp[j] != 0) {
                    int score = degree(i) + degree(j);
                    if (color[i] == color[j]) score += 1000;
                    if (score < bestScore) { bestScore = score; bestA = i; bestB = j; }
                }
        int maxW = 0;
        for (int i = 0; i < n; i++)
            for (int j = 0; j < n; j++)
                if (weight[i][j] > maxW) maxW = weight[i][j];
        int w = maxW + 1;
        addEdge(bestA, bestB);
        weight[bestA][bestB] = weight[bestB][bestA] = w;
        cout << "  Added edge " << edgeName(bestA, bestB) << " with weight " << w
             << (color[bestA] != color[bestB] ? " (different sets, graph stays bipartite)" : "") << endl;
        components = componentLabels(comp);
        if (components == 1) cout << "  The graph is now connected." << endl;
    }

    // ---- 4. sort edges (bubble sort, stable) ----
    Edge edges[MAX_E];
    int m = 0;
    for (int i = 0; i < n; i++)
        for (int j = i + 1; j < n; j++)
            if (adj[i][j] == 1) { edges[m].u = i; edges[m].v = j; edges[m].w = weight[i][j]; m++; }
    for (int pass = 0; pass < m - 1; pass++)
        for (int k = 0; k < m - 1 - pass; k++)
            if (edges[k].w > edges[k + 1].w) {
                Edge temp = edges[k];
                edges[k] = edges[k + 1];
                edges[k + 1] = temp;
            }
    cout << endl << "Edges sorted by weight:" << endl << " ";
    for (int k = 0; k < m; k++) cout << " " << edgeName(edges[k].u, edges[k].v) << "(" << edges[k].w << ")";
    cout << endl;

    // ---- 5. Kruskal with Union-Find ----
    cout << endl << "Kruskal's algorithm (Union-Find detects cycles):" << endl;
    UnionFind sets(n);
    Edge mst[MAX_V];
    int taken = 0, total = 0;
    for (int k = 0; k < m && taken < n - 1; k++) {
        cout << "  " << edgeName(edges[k].u, edges[k].v) << " (" << edges[k].w << ")  ";
        if (sets.unite(edges[k].u, edges[k].v)) {
            mst[taken++] = edges[k];
            total += edges[k].w;
            cout << "ACCEPTED" << endl;
        } else {
            cout << "REJECTED (would form a cycle)" << endl;
        }
    }

    cout << endl << "MST edges (" << taken << "): ";
    for (int k = 0; k < taken; k++)
        cout << (k > 0 ? ", " : "") << edgeName(mst[k].u, mst[k].v) << " (" << mst[k].w << ")";
    cout << endl << "Total weight = " << total << endl;
}

/* ===================================================================
 *                    Loading the graph (input)
 * =================================================================== */
void loadTestGraph1(Graph& g)
{
    g.clear();
    string names[7] = { "A", "B", "C", "D", "E", "F", "G" };
    for (int i = 0; i < 7; i++) g.addVertex(names[i]);
    string ea[8] = { "A", "A", "B", "C", "D", "E", "E", "F" };
    string eb[8] = { "B", "C", "D", "D", "E", "F", "G", "G" };
    for (int k = 0; k < 8; k++) g.addEdge(g.findVertex(ea[k]), g.findVertex(eb[k]));
    cout << "Test Graph 1 loaded (7 vertices, " << g.edgeCount() << " edges)." << endl;
}

void loadTestGraph2(Graph& g)
{
    g.clear();
    string names[7] = { "S1", "S2", "S3", "C1", "C2", "C3", "C4" };
    for (int i = 0; i < 7; i++) g.addVertex(names[i]);
    string ea[5] = { "S1", "S1", "S2", "S3", "S3" };
    string eb[5] = { "C1", "C2", "C2", "C3", "C4" };
    for (int k = 0; k < 5; k++) g.addEdge(g.findVertex(ea[k]), g.findVertex(eb[k]));
    cout << "Test Graph 2 loaded (7 vertices, " << g.edgeCount() << " edges)." << endl;
}

void loadManualGraph(Graph& g)
{
    g.clear();
    int nv = readInt("Number of vertices (1-20): ", 1, 20);
    for (int i = 0; i < nv; i++) {
        while (true) {
            string nm = readLine("  Name of vertex " + intToStr(i + 1) + ": ");
            if (nm == "" || nm.find(' ') != string::npos) { cout << "  Use one word without spaces." << endl; continue; }
            if (g.findVertex(nm) != -1) { cout << "  That name is already used." << endl; continue; }
            g.addVertex(nm);
            break;
        }
    }
    int maxEdges = nv * (nv - 1) / 2;
    int ne = readInt("Number of edges (0-" + intToStr(maxEdges) + "): ", 0, maxEdges);
    for (int k = 0; k < ne; k++) {
        while (true) {
            string a, b;
            string line = readLine("  Edge " + intToStr(k + 1) + " (two names, e.g. A B): ");
            if (!splitTwo(line, a, b)) { cout << "  Please type two vertex names." << endl; continue; }
            int x = g.findVertex(a), y = g.findVertex(b);
            if (x == -1 || y == -1) { cout << "  Unknown vertex name." << endl; continue; }
            if (x == y) { cout << "  A vertex cannot be joined to itself." << endl; continue; }
            g.addEdge(x, y);
            break;
        }
    }
    cout << "Graph entered (" << g.vertexCount() << " vertices, " << g.edgeCount() << " edges)." << endl;
}

void chooseGraph(Graph& g)
{
    cout << endl << "Choose the graph:" << endl;
    cout << "1. Test Graph 1 (A, B, C, D, E, F, G)" << endl;
    cout << "2. Test Graph 2 (students S1-S3 and courses C1-C4)" << endl;
    cout << "3. Enter my own graph (vertices, edges)" << endl;
    int c = readInt("Enter choice: ", 1, 3);
    if (c == 1) loadTestGraph1(g);
    else if (c == 2) loadTestGraph2(g);
    else loadManualGraph(g);
}

int main()
{
    cout << "=============================================================" << endl;
    cout << "        Q2  Graph Theory - Adjacency Matrix Program" << endl;
    cout << "=============================================================" << endl;

    Graph g;
    chooseGraph(g);
    g.showMatrix();

    while (true) {
        cout << endl << "------------------------- MENU -------------------------" << endl;
        cout << "1. Check if the graph is bipartite and, if not, make it bipartite (Part a)" << endl;
        cout << "2. Make the bipartite graph Hamiltonian (Part b)" << endl;
        cout << "3. Make the graph Kruskal-ready and find its MST (Part c)" << endl;
        cout << "4. Show the adjacency matrix" << endl;
        cout << "5. Load another graph" << endl;
        cout << "0. Exit" << endl;
        int choice = readInt("Enter choice: ", 0, 5);

        if (choice == 1) g.partA();
        else if (choice == 2) g.partB();
        else if (choice == 3) g.partC();
        else if (choice == 4) g.showMatrix();
        else if (choice == 5) { chooseGraph(g); g.showMatrix(); }
        else break;
    }
    cout << endl << "Program ended." << endl;
    return 0;
}
