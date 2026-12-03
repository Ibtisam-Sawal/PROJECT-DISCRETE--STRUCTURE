=====================================================================
 DISCRETE STRUCTURES - SEMESTER PROJECT (FALL 2026)
 C++ implementation of Question 1 (a), Question 1 (b) and Question 2
=====================================================================
Group(17) members: MUHAMMAD IBTISAM SAWAL /  ZEESHAN ALI
(Also fill in the names at the top of each .cpp file.)


1. WHAT IS IN THIS FOLDER
---------------------------------------------------------------------
 Q1a_Logic_Simplifier.cpp     Q1 (a)  step-by-step simplification with the 13 laws
 Q1b_Rules_Of_Inference.cpp   Q1 (b)  validity of arguments using truth tables
 Q2_Graph_Theory.cpp          Q2      menu program: bipartite, Hamiltonian, Kruskal
 compile_windows.bat          compiles all three programs on Windows (needs g++)
 compile_linux_mac.sh         the same for Linux / macOS
 test_inputs\                 the exact inputs used for the sample runs
 sample_outputs\              real runs of every required test (for the report)

Every program is ONE self-contained .cpp file. Only Programming
Fundamentals, OOP and Data Structures concepts are used: variables, loops,
functions, strings, arrays, classes, stacks, a queue, binary trees,
recursion, sorting and union-find. No STL containers (vector, map, ...).
The code is plain C++98, so it compiles in Dev-C++, Code::Blocks,
Visual Studio, VS Code (g++) and online compilers.


2. HOW TO RUN
---------------------------------------------------------------------
 Dev-C++ / Code::Blocks : open the .cpp file -> Compile & Run (F11 / F9).
 Command line           : g++ Q1a_Logic_Simplifier.cpp -o Q1a
                          Q1a            (Windows)   or   ./Q1a  (Linux/mac)
 Quick way on Windows   : double-click compile_windows.bat, then run the .exe files.
 Online compiler        : paste one .cpp file and press Run.

Replaying a sample run (gives the same output as sample_outputs\):
    Q1a < test_inputs\Q1a_input.txt

Symbols: Q1 (a) and Q1 (b) print  ¬ ∧ ∨ → ↔ ∴ . The program switches the
Windows console to UTF-8 by itself. If you still see strange characters,
change   const bool SHOW_UNICODE = true;   to   false   at the top of the
file; the programs will then print  ~ & | -> <->  instead.


3. HOW TO TYPE A FORMULA (Q1)
---------------------------------------------------------------------
   NOT  ~  or  !          AND  &  or  ^          OR  |  or  +
   IMPLIES  ->            IFF  <->               constants  T  F
   The Unicode symbols  ¬ ∧ ∨ → ↔  are accepted too.
   Variables are single letters (p, q, r, s). T and F are the constants.
   Precedence: ¬  then  ∧  then  ∨  then  →  then  ↔   (→ groups to the right)

   Example:   (p -> q) & (q -> r) & ~(~p) | F


4. QUESTION 1 (a) - SIMPLIFICATION
---------------------------------------------------------------------
Menu: 1 = simplify an equation, 2 = verify all 13 laws with truth tables.

Input checks (with the exact messages from the project):
   more than 4 variables      -> Rejected: more than 4 distinct variables.
   "pq", "x1", "var"          -> Rejected: variable "pq" is longer than 1 character.
   fewer than 10 tokens       -> Rejected: equation has 7 tokens (minimum is 10).
   more than 20 tokens        -> Rejected: equation has 23 tokens (maximum is 20).
   also: unbalanced brackets, two operators in a row, missing operand,
         missing operator, empty (), unknown symbols such as # or $
   (tokens = variables + constants + operators; brackets are not counted)

How it works:
   tokens -> validation -> expression TREE built with two STACKS
   (shunting-yard) -> laws applied one at a time -> truth-table check.

   Phase 1 removes every ↔ and → first (deepest one first):
        12 Biconditional, 11 Conditional
        (13 Contrapositive is used for the form ¬a → ¬b, which becomes b → a)
   Phase 2 FIXED PRIORITY ORDER - the first law that fits anywhere is used:
        Double Negation, ¬T/¬F, De Morgan, Identity, Domination,
        Negation, Idempotent, Absorption, Distributive, Distributive
        (factoring), Associative, Commutative
   The loop stops when no law applies. Safety limits (200 steps / 300
   tree nodes) guarantee that the program always terminates.
   Laws 3, 5, 8 and 10 also work when the two parts are further apart in
   a chain like  p ∧ q ∧ ¬p ; the step is then labelled
   "(using Commutative & Associative)".

Sample equations (all in sample_outputs\Q1a_output.txt):
   ~(p | (~p & q)) & (r | ~r) & s           -> ¬p ∧ (¬q ∧ s)
   (p <-> q) & (p | q) | (r & F)            -> p ∧ q
   (~q -> ~p) & (p | (p & s)) & (r & r)     -> q ∧ (p ∧ r)
   (p & q) | (p & ~q) | (r & T) | F         -> p ∨ r
   (q | p) & (p | q) & ~(~r) | (s & ~s)     -> r ∧ (p ∨ q)
   Together these use all 13 laws. Every one ends with
   "Truth-table check: EQUIVALENT".


5. QUESTION 1 (b) - RULES OF INFERENCE
---------------------------------------------------------------------
Menu: 1 = the 9 rules, 2 = the 6 project test cases, 3 = your own argument.
A critical row is a row where ALL premises are true.
   Valid -> "Valid" + full truth table, critical rows marked "<-- critical row"
   Not valid -> "False" + one counterexample row

Expected results (sample_outputs\Q1b_output.txt):
   All 9 rules ............................................. Valid
   Test 1  p → q, p  ∴ q ..................................... Valid
   Test 2  p → q, q → r  ∴ p → r ............................. Valid
   Test 3  p ∨ q, ¬p  ∴ q .................................... Valid
   Test 4  p → q, q  ∴ p ..................................... False  (p = F, q = T)
   Test 5  p → q, ¬p  ∴ ¬q ................................... False  (p = F, q = T)
   Test 6  (p → q) ∧ (r → s), p ∨ r  ∴ q ∨ s ................. Valid

OWN ARGUMENT for the viva (option 3):
   Number of premises: 3
   Premise 1: p | q          Premise 2: p -> r          Premise 3: q -> r
   Conclusion: r
   Result: Valid. In words: "Either p or q is true; p gives r and q gives r,
   so r must be true." (proof by cases). It has 3 critical rows and r is T
   in all of them.


6. QUESTION 2 - GRAPH THEORY
---------------------------------------------------------------------
Start: choose Test Graph 1, Test Graph 2 or enter your own graph
(number of vertices, vertex names, number of edges, edges like "A B").
The graph is stored in an adjacency matrix (1 = edge, 0 = no edge).

Part (a)  BFS 2-colouring of every component (queue).
          Graph 1: NOT bipartite, odd cycle E - F - G - E.
          Fix: the edge that closes the cycle (E-G) is split by a new
          vertex H: remove E-G, add E-H and H-G. Re-check -> bipartite:
          Set 1 = {A, D, F, H}   Set 2 = {B, C, E, G}
          Graph 2: bipartite, {S1, S2, S3} and {C1, C2, C3, C4}

Part (b)  Backtracking search for a Hamiltonian circuit and path.
          No circuit; path {B, A, C, D, E, F, G, H}
          Reason: D-E is a bridge; A, B, C ... have degree 2.
          The program tries every missing edge between the two sets and
          lists the ones that create a circuit:  B-F, B-H, C-F, C-H.
          Choose 3 (C-F, the edge F-C of the project). Result:
          circuit {A, B, D, E, H, G, F, C, A}, graph still bipartite.

Part (c)  Weights (answer y to use the project table), undirected check,
          connectivity check, bubble sort of the edges, Kruskal with
          Union-Find.
          Graph 1: accepted E-F, C-D, E-H, A-B, G-H, B-D, D-E,
                   rejected A-C, F-G           ->  Total weight = 29
          Graph 2: 2 components -> edge S2-C3 added with weight 6
                   (lowest-degree vertices of the two components, one in
                   each set, weight = heaviest edge + 1) -> Total weight = 21

Run order for Graph 1: choose 1, then menu 1, 2 (pick 3), 3 (answer y).
Run order for Graph 2: choose 2, then menu 1, 3 (answer y).


7. VIVA POINTS
---------------------------------------------------------------------
 * Why a tree?  Each operator is a node and its operands are children, so
   a law is just a small change of the tree (for example De Morgan turns
   a NOT above an AND into an OR of two NOTs).
 * Why stacks?  The shunting-yard method keeps operators on one stack and
   built sub-trees on another, which handles precedence and brackets.
 * Why does it always stop?  Most laws make the tree smaller, the others
   only reorder it in one direction, and the step/size limits stop any
   very large case (for example many ↔ inside each other).
 * Truth-table check: 2^n rows (n <= 4), original and final must match.
 * Q1 (b): an argument is valid exactly when (premises) → conclusion is a
   tautology, which is what the critical-row test checks.
 * Bipartite = no odd cycle. Adding a vertex in the middle of one edge
   makes that cycle one longer (even).
 * Hamiltonian circuit needs every vertex once; a bridge would have to be
   crossed twice, so no circuit is possible until a second route is added.
 * Kruskal: take edges from lightest to heaviest and skip any edge whose
   two ends already have the same Union-Find root (it would close a cycle).
