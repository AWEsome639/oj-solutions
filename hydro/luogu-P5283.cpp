#include <bits/stdc++.h>
using namespace std;

static const int MAXN = 500005;
static const int MAXNODE = MAXN * 34;

int ch0[MAXNODE];
int ch1[MAXNODE];
int cntNode[MAXNODE];
int trieRoot[MAXN];
unsigned int pref[MAXN];
int totNode = 0;

int trieInsert(int prev, unsigned int v, int bit) {
    int cur = ++totNode;
    ch0[cur] = ch0[prev];
    ch1[cur] = ch1[prev];
    cntNode[cur] = cntNode[prev] + 1;
    if (bit < 0) {
        return cur;
    }
    if ((v >> bit) & 1u) {
        ch1[cur] = trieInsert(ch1[prev], v, bit - 1);
    } else {
        ch0[cur] = trieInsert(ch0[prev], v, bit - 1);
    }
    return cur;
}

unsigned int trieKth(int t, unsigned int v, int k) {
    unsigned int res = 0;
    for (int bit = 31; bit >= 0; --bit) {
        if ((v >> bit) & 1u) {
            int c = ch0[t];
            if (cntNode[c] >= k) {
                res |= (1u << bit);
                t = c;
            } else {
                k -= cntNode[c];
                t = ch1[t];
            }
        } else {
            int c = ch1[t];
            if (cntNode[c] >= k) {
                res |= (1u << bit);
                t = c;
            } else {
                k -= cntNode[c];
                t = ch0[t];
            }
        }
    }
    return res;
}

static char ibuf[1 << 20];
static int ipos = 0;
static int ilen = 0;

static inline char readChar() {
    if (ipos == ilen) {
        ilen = (int)fread(ibuf, 1, sizeof(ibuf), stdin);
        ipos = 0;
        if (ilen == 0) {
            return 0;
        }
    }
    return ibuf[ipos++];
}

static inline unsigned long long readUInt() {
    char c = readChar();
    while (c < '0' || c > '9') {
        c = readChar();
    }
    unsigned long long x = 0;
    while (c >= '0' && c <= '9') {
        x = x * 10 + (unsigned)(c - '0');
        c = readChar();
    }
    return x;
}

struct HeapNode {
    unsigned int val;
    int idx;
    int rank;
    bool operator<(const HeapNode &o) const {
        return val < o.val;
    }
};

int main() {
    int n = (int)readUInt();
    int k = (int)readUInt();

    pref[0] = 0u;
    trieRoot[0] = trieInsert(0, 0u, 31);
    for (int i = 1; i <= n; ++i) {
        unsigned int a = (unsigned int)readUInt();
        pref[i] = pref[i - 1] ^ a;
        trieRoot[i] = trieInsert(trieRoot[i - 1], pref[i], 31);
    }

    priority_queue<HeapNode> pq;
    for (int i = 1; i <= n; ++i) {
        unsigned int best = trieKth(trieRoot[i - 1], pref[i], 1);
        pq.push(HeapNode{best, i, 1});
    }

    long long ans = 0;
    for (int it = 0; it < k; ++it) {
        HeapNode cur = pq.top();
        pq.pop();
        ans += (long long)cur.val;
        if (cur.rank < cur.idx) {
            ++cur.rank;
            cur.val = trieKth(trieRoot[cur.idx - 1], pref[cur.idx], cur.rank);
            pq.push(cur);
        }
    }

    printf("%lld\n", ans);
    return 0;
}
