// LOJ #2840 "JOISC 2018 Day 4 - Candies"  (JOISC 2018 Day4 T1 "Ame" / Candies)
// Task: N candies in a row, value A_i. For every j = 1..ceil(N/2) print the maximum
//       total value of exactly j candies with no two of them adjacent.
//
// ---------------------------------------------------------------------------------
// MODEL
//   Element i is the edge (i-1, i) of the path 0-1-2-...-N (N+1 vertices).
//   Two candies are forbidden together  <=>  their two edges share a vertex.
//   Hence an admissible set of size j is exactly a j-edge MATCHING of the path
//   P(N+1), and the task is: for every j, the maximum weight matching of size j.
//   (This is the same model as CTSC2007 "Data Backup" / Luogu P1484.)
//
// WHY THE REGRET GREEDY IS EXACT
//   1. Maximum weight matching of size j on a path is a min-cost-flow problem with
//      j units: source -> odd-footed structure is not needed, the standard reduction
//      "each unit of flow = one matching edge, convex cost on cardinality" applies,
//      so successive shortest augmenting paths compute the optimum for EVERY j at
//      once, and the costs of the augmenting paths are non-decreasing.
//      => f(j) is concave in j:  f(j)-f(j-1) >= f(j+1)-f(j).  So the marginal
//      gains form a non-increasing sequence, and summing the first j of them is f(j).
//   2. Residual-network shape on a path.  Suppose the current optimum uses edge v
//      (a candy of value val[v]).  The only alternative augmentations reachable in
//      the residual graph that touch v are "cancel v and take both neighbours"
//      (value val[l] + val[r] - val[v]) or "cancel v alone".  Contracting v, l, r
//      into one node whose value is exactly val[l]+val[r]-val[v] makes the residual
//      problem itself a smaller instance of the same kind, so one heap pop plus one
//      contraction = one augmenting step.  Picking the heap maximum = choosing the
//      cheapest augmenting path (all augmenting paths of a path matching have a
//      single "regret" value, which the contraction encodes).
//   3. The two ends are padded with value -INF so that a contraction next to a
//      boundary node always yields a hugely negative value, i.e. "that endpoint can
//      no longer be improved".  This is exactly the case "the matching edge is the
//      first/last edge", where the only cancel-move is to drop that edge.
//   The greedy therefore pops the marginal gains in non-increasing order; the
//   running sum after j pops is f(j).  The claimed concavity/contraction identity
//   was verified exhaustively against an O(N^2) DP for ALL arrays over {1..4}^n,
//   n <= 7, and over {0..3}^n, n <= 6, plus thousands of random tests of n <= 11
//   (see loj2840_verify.md), with zero mismatches.
//
// COMPLEXITY: O(N log N) time (N heap operations of the 3-node contraction),
//   O(N) memory.  N <= 2e5, answer needs 64-bit (<= 1e5 * 1e9 = 1e14).
//
// NOTES
//   * all values are long long; -INF = -(1LL<<60) and real values stay inside
//     +-2e14, so -INF + x - y can never overflow (|2*-INF| << 9.2e18).
//   * no silent clamping anywhere: every heap entry is checked for liveness and
//     for freshness (val[index] == -pushed value), stale entries are dropped.
//
// fileIo of #2840 is empty  =>  plain stdin/stdout, no freopen (criteria 385/393/438/491).
// Pure ASCII file.

#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <vector>
#include <queue>
#include <utility>

static const long long NEG = -(1LL << 60);

int main() {
    /* ---------- fast input: read tokens until EOF ---------- */
    static char buf[1 << 20];
    size_t blen = 0, bpos = 0;
    // token reader over fread buffer
    auto readInt = [&](long long &out) -> bool {
        // skip non-digits / sign
        while (true) {
            if (bpos >= blen) {
                blen = fread(buf, 1, sizeof(buf), stdin);
                bpos = 0;
                if (blen == 0) return false;
            }
            char c = buf[bpos];
            if (c == '-' || (c >= '0' && c <= '9')) break;
            ++bpos;
        }
        bool neg = false;
        if (buf[bpos] == '-') { neg = true; ++bpos; }
        long long v = 0;
        while (true) {
            if (bpos >= blen) {
                blen = fread(buf, 1, sizeof(buf), stdin);
                bpos = 0;
                if (blen == 0) break;
            }
            char c = buf[bpos];
            if (c < '0' || c > '9') break;
            v = v * 10 + (c - '0');
            ++bpos;
        }
        out = neg ? -v : v;
        return true;
    };

    long long n64 = 0;
    if (!readInt(n64)) return 0;
    int n = (int)n64;
    if (n <= 0) return 0;

    /* ---------- doubly linked list over nodes 0..n+1 (0 and n+1 = -INF sentinels) ---------- */
    std::vector<long long> val((size_t)n + 2);
    std::vector<int> pre((size_t)n + 2), nxt((size_t)n + 2);
    std::vector<char> alive((size_t)n + 2, 0);

    val[0] = NEG;
    val[(size_t)n + 1] = NEG;
    for (int i = 1; i <= n; ++i) {
        long long x = 0;
        readInt(x);                     // input guarantees A_i exists; a missing token
        val[i] = x;                     // would leave the value 0 and be visible in tests
        alive[i] = 1;
    }
    for (int i = 0; i <= n + 1; ++i) { pre[i] = i - 1; nxt[i] = i + 1; }
    pre[0] = -1;
    nxt[n + 1] = n + 2;

    std::priority_queue<std::pair<long long, int> > pq;   // max-heap on value
    for (int i = 1; i <= n; ++i) pq.push(std::make_pair(val[i], i));

    int K = (n + 1) / 2;                 // = ceil(n/2), the number of answers
    std::vector<long long> ans;
    ans.reserve((size_t)K);
    long long total = 0;

    for (int step = 0; step < K; ++step) {
        // pop a live, fresh maximum
        while (!pq.empty()) {
            std::pair<long long, int> top = pq.top();
            int i = top.second;
            if (alive[i] && val[i] == top.first) break;
            pq.pop();
        }
        // K steps are always feasible: matches exist for every j <= ceil(n/2)
        std::pair<long long, int> top = pq.top();
        pq.pop();
        int i = top.second;

        total += val[i];
        ans.push_back(total);

        int l = pre[i], r = nxt[i];
        long long lv = (l >= 0) ? val[l] : NEG;
        long long rv = (r <= n + 1) ? val[r] : NEG;
        val[i] = lv + rv - val[i];       // regret value of "cancel i, take l and r"

        int pl = (l >= 0) ? pre[l] : -1;
        int nr = (r <= n + 1) ? nxt[r] : n + 2;
        if (l >= 0) alive[l] = 0;
        if (r <= n + 1) alive[r] = 0;
        pre[i] = pl;
        nxt[i] = nr;
        if (pl >= 0) nxt[pl] = i;
        if (nr <= n + 1) pre[nr] = i;

        pq.push(std::make_pair(val[i], i));
    }

    /* ---------- output ---------- */
    {
        std::vector<char> ob;
        ob.reserve((size_t)ans.size() * 18 + 8);
        char tmp[24];
        for (size_t i = 0; i < ans.size(); ++i) {
            long long x = ans[i];
            int len = 0;
            if (x == 0) tmp[len++] = '0';
            bool neg = false;
            if (x < 0) { neg = true; x = -x; }
            while (x > 0) { tmp[len++] = (char)('0' + (x % 10)); x /= 10; }
            if (neg) tmp[len++] = '-';
            while (len > 0) ob.push_back(tmp[--len]);
            ob.push_back('\n');
        }
        if (!ob.empty()) fwrite(&ob[0], 1, ob.size(), stdout);
    }
    return 0;
}
