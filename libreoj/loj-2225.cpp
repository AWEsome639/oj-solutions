// LOJ 2225 / AHOI2014 "Knight Game"
//
// Model.  Let d[i] = minimum stamina needed to completely kill ONE monster of
// type i.  Killing one monster of type i offers exactly two choices:
//   * physical attack: cost S_i, then the corpse spawns R_i new monsters
//     v_1..v_{R_i}, each of which still has to be killed  ->  S_i + sum d[v];
//   * magic attack: cost K_i and the monster is gone      ->  K_i.
// Thus d[i] = min(K_i, S_i + sum_{v in spawn(i)} d[v]) with d[] the LEAST
// solution of this system (game values = infimum over finite strategies; all
// costs are >= 1, so an optimal strategy never repeats a state forever and the
// infimum is attained by a finite tree).  Cycles and self-spawns in the input
// are therefore harmless: they only produce equations that a finite strategy
// would never use.
//
// Algorithm (Dijkstra on an AND-OR graph, O((N + sum R) log N)).
//   Start with d[i] = K_i for every i and push all of them into a min-heap.
//   Keep cnt[i] = number of spawn-children of i not finalized yet and
//   sum[i] = sum of d[] over the children already finalized.  Repeatedly pop
//   the smallest d[u], finalize it, then for every parent p that spawns u do
//   cnt[p]--, sum[p] += d[u].  When cnt[p] reaches 0 the exact magic cost
//   S_p + sum[p] becomes known; relax d[p] with it.
//   Why finalizing the popped u is safe: every child still unfinalized has
//   d >= d[u] (heap order) and every S >= 1, so any magic candidate that still
//   waits for such a child is strictly larger than d[u]; hence d[u] is final.
//   (This is the usual Dijkstra argument, valid because all costs are >= 1.)
//
// Overflow.  d[i] <= K_i <= 5e14 fits in signed 64-bit, but the intermediate
// magic sum over up to sum R <= 1e6 children can reach 1e6 * 5e14 = 5e20,
// which exceeds 2^63-1 ~ 9.22e18.  So sum[] is __int128 (NOT clamped: the
// comparison cand < d[p] is exact); d[] itself stays long long.
//
// Constraint coverage (judgeInfo has no subtasks; every test is full scale):
//   N = 2 (minimum), R_i = 1, S_i = K_i = 1     -> plain Dijkstra, answer 1.
//   sum R_i = 1e6, N = 2e5                      -> MAXM reverse edges, 1 s.
//   K_i = S_i = 5e14                            -> 64-bit distances.
//   self-spawn / cycles / repeated child ids    -> handled by the fixed point.
//   physical attack cheaper than magic          -> min() picks it automatically.
//
// ASCII only, C++14, reads stdin / writes stdout (judgeInfo.fileIo is empty).

#include <cstdio>
#include <cstring>
#include <queue>
#include <vector>

static const int MAXN = 200005;
static const int MAXM = 1200005;  // sum R_i <= 1e6, 20% margin

static int ecnt;
static int head[MAXN];   // reverse adjacency: parents that spawn this node
static int nxt[MAXM];
static int to[MAXM];

static long long S[MAXN];  // physical attack cost
static long long K[MAXN];  // magic attack cost
static int cnt[MAXN];      // unfinalized spawn-children
static __int128 sum[MAXN]; // sum of d[] over finalized spawn-children
static long long d[MAXN];
static bool done_[MAXN];

static char ibuf[1 << 20];
static int ipos = 0, ilen = 0;

static inline int gc() {
    if (ipos == ilen) {
        ilen = (int)fread(ibuf, 1, sizeof(ibuf), stdin);
        ipos = 0;
        if (ilen <= 0) return -1;
    }
    return (unsigned char)ibuf[ipos++];
}

static bool readLL(long long &x) {
    int c = gc();
    while (c != -1 && (c < '0' || c > '9')) c = gc();
    if (c == -1) return false;
    long long v = 0;
    while (c >= '0' && c <= '9') {
        v = v * 10 + (c - '0');
        c = gc();
    }
    x = v;
    return true;
}

static bool readInt(int &x) {
    long long t;
    if (!readLL(t)) return false;
    x = (int)t;
    return true;
}

typedef std::pair<long long, int> pli;

int main() {
    int n;
    if (!readInt(n)) return 0;
    if (n < 1) return 0;  // nothing to print for an empty instance

    ecnt = 0;
    memset(head, 0, sizeof(int) * (size_t)(n + 1));

    for (int i = 1; i <= n; ++i) {
        long long s, k;
        int r;
        if (!readLL(s)) return 0;
        if (!readLL(k)) return 0;
        if (!readInt(r)) return 0;
        S[i] = s;
        K[i] = k;
        cnt[i] = r;
        for (int j = 0; j < r; ++j) {
            int v;
            if (!readInt(v)) return 0;
            // edge v -> i : parent i spawns child v
            ++ecnt;
            to[ecnt] = i;
            nxt[ecnt] = head[v];
            head[v] = ecnt;
        }
    }

    // Defensive: the statement guarantees R_i >= 1, but a monster that spawns
    // nothing must still be killable by a physical attack for S_i.  With no
    // children the magic candidate S_i + 0 never gets triggered by an edge, so
    // seed it directly (this branch is dead for all legal inputs R_i >= 1).
    std::priority_queue< pli, std::vector<pli>, std::greater<pli> > pq;
    for (int i = 1; i <= n; ++i) {
        d[i] = K[i];
        if (cnt[i] == 0 && S[i] < d[i]) d[i] = S[i];
        done_[i] = false;
        sum[i] = 0;
        pq.push(pli(d[i], i));
    }

    while (!pq.empty()) {
        pli cur = pq.top();
        pq.pop();
        int u = cur.second;
        long long du = cur.first;
        if (done_[u] || du != d[u]) continue;  // stale entry / already final
        done_[u] = true;
        for (int e = head[u]; e; e = nxt[e]) {
            int p = to[e];  // p spawns u
            --cnt[p];
            sum[p] += (__int128)du;
            if (cnt[p] == 0 && !done_[p]) {
                __int128 cand = (__int128)S[p] + sum[p];
                if (cand < (__int128)d[p]) {
                    d[p] = (long long)cand;
                    pq.push(pli(d[p], p));
                }
            }
        }
    }

    printf("%lld\n", d[1]);
    return 0;
}
