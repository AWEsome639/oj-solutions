// LibreOJ 3048 -- "Twelve Provinces Joint Examination 2019: XOR Zongzi"
//
// Task
//   Given a[1..n] with 0 <= a_i <= 2^32-1 and k, pick k distinct subarrays
//   [l,r] (1 <= l <= r <= n) and maximize the sum of their XOR values.
//
// Reduction (bijection)
//   pre[0] = 0, pre[i] = a[1]^...^a[i].  Then XOR(l..r) = pre[r] ^ pre[l-1].
//   The map [l,r] -> (r, l-1) is a bijection onto {(r,j) : 0 <= j < r <= n}.
//   Hence the multiset of all subarray XORs is the disjoint union over r of
//       S_r = { pre[r] ^ pre[j] : 0 <= j <= r-1 }.
//
// Structure: persistent binary trie, 32 levels, MSB first.
//   ver[i] is the version holding pre[0..i].  On one version, the k-th
//   largest value of (x ^ y) is found greedily from the MSB: at a node the
//   child with bit opposite to x's bit produces result bit 1; its counter
//   says how many stored numbers take that branch, so rank k can be routed
//   exactly.  32 steps per query, and each version shares untouched
//   subtrees with the previous one, so a version costs 33 new nodes.
//   Why greedy is exact: the numbers are compared by the value x ^ y, whose
//   bits are decided from the MSB down; taking the 1-branch whenever at
//   least k numbers remain there keeps all k best candidates, and otherwise
//   the whole 1-branch (c < k numbers) is strictly better than any number
//   from the 0-branch, so it is taken entirely and the search continues for
//   rank k-c in the 0-branch.  By induction this returns exactly rank k.
//
// Selection: k-way merge with a max-heap.
//   S_r is version r-1.  Push rank 1 of every S_r.  Repeat k times: pop the
//   maximum (v,r,t), add v, query rank t+1 of the same version and push it
//   back when t+1 <= r.  Invariant: the heap always holds the largest
//   not-yet-used element of each S_r; therefore every pop is the next
//   largest element of the union.  So the k pops are the k largest elements
//   of the union, i.e. the optimal choice of k distinct subarrays.
//
// Complexity
//   Time  O(32*(n+k))  (~2.2e7 trie steps for n=5e5, k=2e5)
//   Memory O(32*n) ints (1.65e7 nodes -> 198 MB), fits 1024 MiB.
//
// Official subtask coverage (all by the same code path):
//   tests 1-8    n<=1e3, k<=1e3   -> fine
//   tests 9-12   n<=5e5, k<=1e3   -> at most 1e3 pops
//   tests 13-16  n<=1e3, k<=2e5   -> at most n(n+1)/2 = 5e5 pops, heap drains
//   tests 17-20  n<=5e5, k<=2e5   -> 32*(7e5) steps, 198 MB
//   Defensive: if k ever exceeded the number of subarrays the program would
//   report an error on stderr and exit(1) instead of silently truncating
//   (official data keeps k <= n(n-1)/2, so this branch is unreachable).
//
// Pitfalls handled
//   * a_i may equal 2^32-1: read as unsigned (signed overflow is UB), and
//     every shift uses "1u << b" with b <= 31 (int >> 32 would be UB).
//   * The answer needs 64 bits: k*(2^32-1) ~ 8.6e14.
//   * The candidate set of r is pre[0..r-1] (version r-1), never pre[r]
//     itself, otherwise the empty subarray (xor 0) would leak in.

#include <cstdio>
#include <queue>
#include <vector>

typedef unsigned int uint;
typedef long long ll;

static const int MAXN = 500000;
static const int BITS = 32;
static const int MAXNODE = (MAXN + 1) * (BITS + 1) + 5;

static int ch[MAXNODE][2];
static int cnt[MAXNODE];
static int ver[MAXN + 2];
static uint pre[MAXN + 2];
static int tot;

static int newNode() {
    ++tot;
    ch[tot][0] = 0;
    ch[tot][1] = 0;
    cnt[tot] = 0;
    return tot;
}

static int insertTrie(int prev, uint x) {
    int root = newNode();
    cnt[root] = cnt[prev] + 1;
    int cur = root;
    int p = prev;
    for (int b = BITS - 1; b >= 0; --b) {
        int bit = (int)((x >> b) & 1u);
        int other = bit ^ 1;
        ch[cur][other] = ch[p][other];
        int nxt = newNode();
        ch[cur][bit] = nxt;
        cnt[nxt] = cnt[ch[p][bit]] + 1;
        cur = nxt;
        p = ch[p][bit];
    }
    return root;
}

static uint queryKth(int u, uint x, int k) {
    uint res = 0;
    for (int b = BITS - 1; b >= 0; --b) {
        int xb = (int)((x >> b) & 1u);
        int want = xb ^ 1;
        int c = cnt[ch[u][want]];
        if (c >= k) {
            res |= (1u << b);
            u = ch[u][want];
        } else {
            k -= c;
            u = ch[u][want ^ 1];
        }
    }
    return res;
}

struct Item {
    uint val;
    int r;
    int rank;
};

struct ItemLess {
    bool operator()(const Item &a, const Item &b) const {
        return a.val < b.val;
    }
};

static char ibuf[1 << 16];
static int ipos = 0, ilen = 0;

static int gc() {
    if (ipos == ilen) {
        ilen = (int)fread(ibuf, 1, sizeof(ibuf), stdin);
        ipos = 0;
        if (ilen <= 0) return -1;
    }
    return (unsigned char)ibuf[ipos++];
}

static uint readUInt() {
    int c = gc();
    while (c < '0' || c > '9') {
        if (c < 0) return 0;
        c = gc();
    }
    uint v = 0;
    while (c >= '0' && c <= '9') {
        v = v * 10u + (uint)(c - '0');
        c = gc();
    }
    return v;
}

int main() {
    int n = (int)readUInt();
    int k = (int)readUInt();

    tot = 0;
    pre[0] = 0;
    ver[0] = insertTrie(0, 0u);
    for (int i = 1; i <= n; ++i) {
        uint a = readUInt();
        pre[i] = pre[i - 1] ^ a;
        ver[i] = insertTrie(ver[i - 1], pre[i]);
    }

    std::priority_queue<Item, std::vector<Item>, ItemLess> pq;
    for (int r = 1; r <= n; ++r) {
        Item it;
        it.val = queryKth(ver[r - 1], pre[r], 1);
        it.r = r;
        it.rank = 1;
        pq.push(it);
    }

    ll ans = 0;
    for (int t = 0; t < k; ++t) {
        if (pq.empty()) {               // impossible: k <= n(n+1)/2 per constraints
            fprintf(stderr, "k exceeds the number of subarrays\n");
            return 1;                   // loud failure, never a silent truncation
        }
        Item cur = pq.top();
        pq.pop();
        ans += (ll)cur.val;
        int nxtRank = cur.rank + 1;
        if (nxtRank <= cur.r) {
            Item nx;
            nx.val = queryKth(ver[cur.r - 1], pre[cur.r], nxtRank);
            nx.r = cur.r;
            nx.rank = nxtRank;
            pq.push(nx);
        }
    }
    printf("%lld\n", ans);
    return 0;
}
