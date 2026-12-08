// LibreOJ 2305 - "Game" (NOI 2017)
//
// ---------------------------------------------------------------------------
// Statement recap
//   n games.  Game i uses one of three cars A/B/C on a map of type
//     'a' -> cars {B,C}   ('A' is unsuitable)     2 choices
//     'b' -> cars {A,C}   ('B' is unsuitable)     2 choices
//     'c' -> cars {A,B}   ('C' is unsuitable)     2 choices
//     'x' -> cars {A,B,C} (all suitable)          3 choices, at most d <= 8 such maps
//   m requirements (i, hi, j, hj): "if game i uses car hi then game j must use hj".
//   Output any valid assignment of one car per game, or -1 if there is none.
//
// ---------------------------------------------------------------------------
// 1. Encoding each game as a Boolean variable
//
//   Every game has either 2 available cars (maps a/b/c) or, for map 'x', we
//   will restrict it to 2 of its 3 cars (see 2.).  Order the two available cars
//   of game i as (slot 0, slot 1).  Define the Boolean variable X_i by
//        X_i = 0  <=>  game i uses slotCar[i][0]
//        X_i = 1  <=>  game i uses slotCar[i][1]
//   Node 2*i+0 of the implication graph is the literal "X_i = 0",
//   node 2*i+1 is the literal "X_i = 1"; they are negations of each other.
//
// 2. Handling maps of type 'x' (at most d <= 8): enumeration of 2^d cases
//
//   An 'x' game is restricted to one of the two pairs
//        pair 0 = {B,C}  (exactly the map 'a' pair)
//        pair 1 = {A,C}  (exactly the map 'b' pair)
//   and we enumerate all 2^d choices of the pair for all 'x' games.
//
//   Completeness: take any valid assignment of the original problem.  For each
//   'x' game look at the car it uses: car B is allowed only by pair 0, car A
//   only by pair 1, car C by both.  Choose the pair of that game accordingly
//   (pair 0 for B, pair 1 for A, either one for C).  This is one of the
//   enumerated combinations, and under it every game keeps its original car,
//   so that combination's 2-SAT instance is satisfiable.
//
//   Soundness: under any combination, every game uses a car from its chosen
//   pair, which is a subset of the cars the map allows.  Hence every solution
//   of the restricted instance is a legal assignment of the original problem.
//
//   Therefore the original problem is solvable iff one of the 2^d restricted
//   2-SAT instances is satisfiable.  Only 'x' games that occur in some
//   requirement matter; the others can be given any car ('A' is always legal).
//
// 3. Turning a requirement into clauses
//
//   Requirement (i, hi, j, hj) is the clause
//        NOT (game i = hi)  OR  (game j = hj).
//   Let ai be the slot of car hi in game i's pair, aj the slot of hj in j's.
//     * hi is not in i's pair: the left part is always true, the requirement
//       imposes nothing -> skip it.
//     * hi is allowed, hj is not in j's pair: the clause becomes the unit
//       clause NOT (i = hi), encoded by the implication (i = hi)->(i != hi).
//     * both allowed: two implications (standard 2-SAT clause encoding)
//           (i = hi) -> (j = hj)        [node 2i+ai  -> node 2j+aj]
//           (j != hj) -> (i != hi)      [node 2j+1-aj -> node 2i+1-ai]
//       Both are needed: one implication alone is not equivalent to the clause
//       (2-SAT clauses are stored as an implication plus its contrapositive).
//
// 4. 2-SAT: satisfiability criterion and how the assignment is read off
//
//   Theorem: the instance is unsatisfiable iff some variable has X_i and
//   NOT X_i in the same strongly connected component (SCC).
//   Proof: if both literals of a variable share an SCC, then X_i => NOT X_i and
//   NOT X_i => X_i, so no value of X_i satisfies all implications; every
//   satisfying assignment must satisfy all implications, contradiction.
//   Conversely, if no variable has both literals in one SCC, this assignment
//   satisfies every clause: order the SCCs topologically (edges go from earlier
//   to later) and set a literal L to true iff SCC(L) is later than SCC(NOT L).
//   Suppose a clause (p OR q) were violated: p = q = false, so the rule chose
//   NOT p true and NOT q true, i.e. SCC(p) < SCC(NOT p) and
//   SCC(q) < SCC(NOT q) in topological order.  The clause edges NOT p -> q and
//   NOT q -> p give SCC(q) <= SCC(NOT p) and SCC(p) <= SCC(NOT q).  Chaining:
//        SCC(q) <= SCC(NOT p) < SCC(p) <= SCC(NOT q) < SCC(q),
//   a contradiction.  Hence the assignment satisfies all clauses.
//   Our Tarjan implementation numbers SCCs in the order they are popped, which
//   is the *reverse* topological order (a component is finished after all of
//   its successors).  So "later in topological order" means "smaller SCC
//   number", and the value of X_i is the slot whose literal node has the
//   smaller number.
//
// 5. Implementation notes / complexity
//
//   Only games that appear in at least one requirement enter the graph; every
//   other game is unconstrained and gets a default legal car ('a'->B, else A).
//   Requirements that involve an enumerated 'x' game are "dynamic" (their
//   clause set depends on the mask); all others are "static".  The static part
//   of the implication graph is built once and, per mask, only the few dynamic
//   edges are prepended, so one mask costs one SCC pass over the static graph.
//
//   A pre-check runs the SCC once on the static graph only.  Deleting clauses
//   can only make an instance easier, so if this relaxation is unsatisfiable,
//   every mask is unsatisfiable and the answer is -1 at once.
//
//   One 2-SAT check is O(n + m) time and memory.  There are 2^e checks with
//   e <= d <= 8, so the total is O(2^d * (n + m)) time and O(n + m) memory.
//   n <= 5*10^4, m <= 10^5.  Tarjan is iterative (no recursion), and DFS
//   stamps are compared against a monotonically growing timer instead of being
//   re-initialised for every mask.
//
// ---------------------------------------------------------------------------

#include <cstdio>
#include <cstring>
#include <cmath>
#include <algorithm>

using namespace std;

static const int MAXN = 50005;
static const int MAXM = 100005;
static const int MAXV = MAXN * 2;
static const int MAXE = MAXM * 2 + 16;

static int N, M;
static char S[MAXN];

// requirements as read; cars are encoded as 0 = A, 1 = B, 2 = C
static int rI[MAXM], rJ[MAXM], rCarI[MAXM], rCarJ[MAXM];
// compact variable indices of the two games (only active games get one)
static int cI[MAXM], cJ[MAXM];

// game type: 0 = 'a', 1 = 'b', 2 = 'c', 3 = 'x'
static int gameType[MAXN];
// compact variable index of a game, -1 when the game is not active
static int gameIdx[MAXN];
static int activeCnt;

// slotCar[i][s] = car of slot s of game i; carSlot[i][c] = slot of car c or -1
static int slotCar[MAXN][2];
static int carSlot[MAXN][3];

// 'x' games: xList holds all of them in input order, xIndexOf maps a game to
// its position there; xEnum/xCnt are the ones that must be enumerated.
static int xCnt;
static int xList[8];
static int xIndexOf[MAXN];
static int xBitOf[MAXN];
static int xEnum[8];
static int xEnumCnt;

// graph: static edges are [0, statE), dynamic edges are [statE, dynE)
static int statE, dynE;
static int head[MAXV], headF[MAXV], nxt[MAXE], to[MAXE];

// dynamic requirements
static int dynCnt;
static int dI[MAXM], dJ[MAXM], dCarI[MAXM], dCarJ[MAXM], dCI[MAXM], dCJ[MAXM];

// Tarjan
static int dfn[MAXV], low[MAXV], comp[MAXV], iterEdge[MAXV], pathStk[MAXV], sccStk[MAXV];
static char onStk[MAXV];

// touched-node bookkeeping for dynamic edges
static int touchMark[MAXV];
static int touched[MAXV];
static int touchedCnt;

static char ioBuf[1 << 22];
static int ioLen = 0, ioPos = 0;

static inline int readChar() {
    if (ioPos == ioLen) {
        ioLen = (int)fread(ioBuf, 1, sizeof(ioBuf), stdin);
        ioPos = 0;
        if (ioLen <= 0) return -1;
    }
    return (unsigned char)ioBuf[ioPos++];
}

static inline int readInt() {
    int c = readChar();
    while (c < '0' || c > '9') {
        if (c < 0) return 0;
        c = readChar();
    }
    int x = 0;
    while (c >= '0' && c <= '9') {
        x = x * 10 + (c - '0');
        c = readChar();
    }
    return x;
}

static inline int readCar() {
    int c = readChar();
    while (c != 'A' && c != 'B' && c != 'C') {
        if (c < 0) return 0;
        c = readChar();
    }
    return c - 'A';
}

static inline void addEdge(int u, int v) {
    to[dynE] = v;
    nxt[dynE] = head[u];
    head[u] = dynE++;
}

// set the two-slot restriction of one game from two car codes
static inline void setPair(int g, int c0, int c1) {
    slotCar[g][0] = c0;
    slotCar[g][1] = c1;
    carSlot[g][0] = carSlot[g][1] = carSlot[g][2] = -1;
    carSlot[g][c0] = 0;
    carSlot[g][c1] = 1;
}

// ---------------------------------------------------------------------------
// Iterative Tarjan SCC over head[] / nxt[] / to[].
// dfn[v] <= base means "not visited in this pass": dfn is never cleared, the
// timer only grows, so every old value is <= base.
// ---------------------------------------------------------------------------
static int tarjanPass(int V, int &timer) {
    const int base = timer;
    int sccCnt = 0, pathTop = 0, sccTop = 0;
    for (int s = 0; s < V; s++) {
        if (dfn[s] > base) continue;
        dfn[s] = low[s] = ++timer;
        iterEdge[s] = head[s];
        pathStk[pathTop++] = s;
        sccStk[sccTop++] = s;
        onStk[s] = 1;
        while (pathTop > 0) {
            int u = pathStk[pathTop - 1];
            int e = iterEdge[u];
            if (e != -1) {
                iterEdge[u] = nxt[e];
                int w = to[e];
                if (dfn[w] <= base) {
                    dfn[w] = low[w] = ++timer;
                    iterEdge[w] = head[w];
                    pathStk[pathTop++] = w;
                    sccStk[sccTop++] = w;
                    onStk[w] = 1;
                } else if (onStk[w] && dfn[w] < low[u]) {
                    low[u] = dfn[w];
                }
            } else {
                --pathTop;
                if (low[u] == dfn[u]) {
                    ++sccCnt;
                    int x;
                    do {
                        x = sccStk[--sccTop];
                        onStk[x] = 0;
                        comp[x] = sccCnt;
                    } while (x != u);
                }
                if (pathTop > 0) {
                    int p = pathStk[pathTop - 1];
                    if (low[u] < low[p]) low[p] = low[u];
                }
            }
        }
    }
    return sccCnt;
}

int main() {
    N = readInt();
    readInt();  // d is not needed: the actual number of 'x' maps is counted

    if (N <= 0) {
        printf("\n");
        return 0;
    }

    // read the map string S
    {
        int c = readChar();
        while (c == ' ' || c == '\n' || c == '\r' || c == '\t') c = readChar();
        for (int i = 0; i < N; i++) {
            S[i] = (char)c;
            c = readChar();
        }
    }
    S[N] = 0;

    M = readInt();
    for (int k = 0; k < M; k++) {
        rI[k] = readInt() - 1;
        rCarI[k] = readCar();
        rJ[k] = readInt() - 1;
        rCarJ[k] = readCar();
    }

    // classify maps and fix the two-slot restriction of a/b/c games
    xCnt = 0;
    for (int i = 0; i < N; i++) {
        char ch = S[i];
        if (ch == 'a') { gameType[i] = 0; setPair(i, 1, 2); }       // {B,C}
        else if (ch == 'b') { gameType[i] = 1; setPair(i, 0, 2); }  // {A,C}
        else if (ch == 'c') { gameType[i] = 2; setPair(i, 0, 1); }  // {A,B}
        else {
            gameType[i] = 3;
            xIndexOf[i] = xCnt;
            xList[xCnt++] = i;
            setPair(i, 1, 2);                                       // 'x', default {B,C}
        }
        xBitOf[i] = -1;
        gameIdx[i] = -1;
    }

    // active games = games that occur in some requirement
    for (int k = 0; k < M; k++) {
        gameIdx[rI[k]] = 0;
        gameIdx[rJ[k]] = 0;
    }
    activeCnt = 0;
    for (int i = 0; i < N; i++) if (gameIdx[i] == 0) gameIdx[i] = activeCnt++;
    for (int k = 0; k < M; k++) {
        cI[k] = gameIdx[rI[k]];
        cJ[k] = gameIdx[rJ[k]];
    }

    // Build the static implication graph and collect the dynamic requirements.
    memset(head, 0xff, sizeof(int) * (2 * activeCnt));
    dynE = 0;
    dynCnt = 0;
    // A requirement touching an 'x' game can still be static: car C is slot 1
    // in both pairs, so only a car A/B on an 'x' side makes the clause depend
    // on the mask.
    for (int k = 0; k < M; k++) {
        int gi = rI[k], gj = rJ[k];
        // 1 <= i,j <= N is guaranteed by the statement; the range test only
        // keeps the array indexes memory-safe if a malformed input appears.
        if (gi < 0 || gi >= N || gj < 0 || gj >= N) continue;
        int needsBit = 0;
        if (gameType[gi] == 3 && gameIdx[gi] >= 0 && rCarI[k] != 2) needsBit = 1;
        if (gameType[gj] == 3 && gameIdx[gj] >= 0 && rCarJ[k] != 2) needsBit = 1;
        if (needsBit) {
            dI[dynCnt] = gi; dCI[dynCnt] = cI[k];
            dJ[dynCnt] = gj; dCJ[dynCnt] = cJ[k];
            dCarI[dynCnt] = rCarI[k]; dCarJ[dynCnt] = rCarJ[k];
            dynCnt++;
            continue;
        }
        int ai = carSlot[gi][rCarI[k]];
        if (ai < 0) continue;                       // requirement always true
        int aj = carSlot[gj][rCarJ[k]];
        int u = 2 * cI[k] + ai;
        int ub = 2 * cI[k] + (1 - ai);
        if (aj < 0) {
            addEdge(u, ub);                         // unit clause NOT (i = hi)
        } else {
            addEdge(u, 2 * cJ[k] + aj);
            addEdge(2 * cJ[k] + (1 - aj), ub);
        }
    }
    statE = dynE;
    memcpy(headF, head, sizeof(int) * (2 * activeCnt));

    // Bits of 'x' games whose pair never influences any clause need not be
    // enumerated: fixing such a game to pair 0 changes no implication.
    {
        int used[8] = {0, 0, 0, 0, 0, 0, 0, 0};
        for (int k = 0; k < dynCnt; k++) {
            int gi = dI[k], gj = dJ[k];
            if (gameType[gi] == 3 && gameIdx[gi] >= 0 && dCarI[k] != 2) used[xIndexOf[gi]] = 1;
            if (gameType[gj] == 3 && gameIdx[gj] >= 0 && dCarJ[k] != 2) used[xIndexOf[gj]] = 1;
        }
        xEnumCnt = 0;
        for (int t = 0; t < xCnt; t++) {
            int g = xList[t];
            if (gameIdx[g] >= 0 && used[t]) {
                xBitOf[g] = xEnumCnt;
                xEnum[xEnumCnt++] = g;
            }
        }
    }

    const int V = 2 * activeCnt;
    int timer = 0;

    // Pre-check on the static graph.  Deleting every clause that mentions an
    // enumerated 'x' game can only weaken the instance, so "unsatisfiable after
    // deletion" implies every mask is unsatisfiable.
    {
        tarjanPass(V, timer);
        int bad = 0;
        for (int v = 0; v < activeCnt; v++) {
            if (comp[2 * v] == comp[2 * v + 1]) { bad = 1; break; }
        }
        if (bad) {
            printf("-1\n");
            return 0;
        }
    }

    const int totalMask = 1 << xEnumCnt;

    if (xEnumCnt == 0) {
        // the whole instance was static: the pre-check already solved it
        for (int i = 0; i < N; i++) {
            int v = gameIdx[i];
            if (v < 0) {
                int car = (gameType[i] == 0) ? 1 : 0;  // 'a' forbids A, all others allow A
                putchar('A' + car);
            } else {
                int slot = (comp[2 * v] < comp[2 * v + 1]) ? 0 : 1;
                putchar('A' + slotCar[i][slot]);
            }
        }
        putchar('\n');
        return 0;
    }

    touchedCnt = 0;
    for (int mask = 0; mask < totalMask; mask++) {
        // restore head[] for the nodes touched by the previous mask
        for (int t = 0; t < touchedCnt; t++) head[touched[t]] = headF[touched[t]];
        touchedCnt = 0;
        dynE = statE;

        // apply the pair of every enumerated 'x' game
        for (int t = 0; t < xEnumCnt; t++) {
            if ((mask >> t) & 1) setPair(xEnum[t], 0, 2);  // {A,C}
            else                 setPair(xEnum[t], 1, 2);  // {B,C}
        }

        // add the dynamic implications of this mask
        for (int k = 0; k < dynCnt; k++) {
            int ai = carSlot[dI[k]][dCarI[k]];
            if (ai < 0) continue;
            int aj = carSlot[dJ[k]][dCarJ[k]];
            int u = 2 * dCI[k] + ai;
            int ub = 2 * dCI[k] + (1 - ai);
            if (aj < 0) {
                addEdge(u, ub);
                if (touchMark[u] != mask + 1) { touchMark[u] = mask + 1; touched[touchedCnt++] = u; }
            } else {
                int v1 = 2 * dCJ[k] + aj;
                int v2 = 2 * dCJ[k] + (1 - aj);
                addEdge(u, v1);
                if (touchMark[u] != mask + 1) { touchMark[u] = mask + 1; touched[touchedCnt++] = u; }
                addEdge(v2, ub);
                if (touchMark[v2] != mask + 1) { touchMark[v2] = mask + 1; touched[touchedCnt++] = v2; }
            }
        }

        tarjanPass(V, timer);

        int bad = 0;
        for (int v = 0; v < activeCnt; v++) {
            if (comp[2 * v] == comp[2 * v + 1]) { bad = 1; break; }
        }
        if (bad) continue;

        for (int i = 0; i < N; i++) {
            int v = gameIdx[i];
            if (v < 0) {
                int car = (gameType[i] == 0) ? 1 : 0;
                putchar('A' + car);
            } else {
                int slot = (comp[2 * v] < comp[2 * v + 1]) ? 0 : 1;
                putchar('A' + slotCar[i][slot]);
            }
        }
        putchar('\n');
        return 0;
    }

    printf("-1\n");
    return 0;
}
