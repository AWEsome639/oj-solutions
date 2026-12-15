#include <cstdio>
#include <cstring>
#include <algorithm>
using namespace std;
typedef long long ll;
static const int MAXN = 1000005;
static ll a[MAXN];
static ll flowv[MAXN];   /* accumulated up-flow during processing; final signed state */
static ll best[MAXN];    /* best absorption capacity from closed children */
static ll pcap[MAXN];    /* capacity of edge to parent */
static int parent_[MAXN];
static int order_[MAXN];
static int head[MAXN], nxt_[2 * MAXN], to_[2 * MAXN];
static ll cap_[2 * MAXN];
static int edgeCnt;
static char buf[1 << 20];
static int bufLen = 0, bufPos = 0;
static inline int gc() {
    if (bufPos == bufLen) { bufLen = (int)fread(buf, 1, sizeof(buf), stdin); bufPos = 0; if (bufLen <= 0) return 0; }
    return buf[bufPos++];
}
static inline ll rdll() {
    int c; do { c = gc(); } while (c <= ' ' && c);
    ll x = 0;
    while (c >= '0' && c <= '9') { x = x * 10 + (c - '0'); c = gc(); }
    return x;
}
static inline void addEdge(int x, int y, ll b) {
    to_[edgeCnt] = y; cap_[edgeCnt] = b; nxt_[edgeCnt] = head[x]; head[x] = edgeCnt++;
}
int main() {
    int n = (int)rdll();
    if (n <= 0) return 0;
    for (int i = 1; i <= n; ++i) {
        a[i] = rdll();
        flowv[i] = a[i];
        best[i] = 0;
        head[i] = -1;
        parent_[i] = 0;
    }
    edgeCnt = 0;
    for (int i = 1; i < n; ++i) {
        int x = (int)rdll(), y = (int)rdll();
        ll b = rdll();
        addEdge(x, y, b);
        addEdge(y, x, b);
    }
    /* BFS order: parent before child */
    int ordLen = 0;
    order_[ordLen++] = 1;
    parent_[1] = 0;
    pcap[1] = 0;
    for (int i = 0; i < ordLen; ++i) {
        int u = order_[i];
        for (int e = head[u]; e != -1; e = nxt_[e]) {
            int v = to_[e];
            if (v == parent_[u]) continue;
            parent_[v] = u;
            pcap[v] = cap_[e];
            order_[ordLen++] = v;
        }
    }
    ll exits = 0;
    for (int i = ordLen - 1; i >= 0; --i) {
        int u = order_[i];
        ll up = flowv[u];
        ll mx = best[u];
        ll res;
        if (up <= mx) {
            ll dp = mx - up;
            res = -(dp + 1);
        } else if (pcap[u] >= up) {
            res = up;
        } else {
            ++exits;
            res = -(pcap[u] + 1);
        }
        if (u != 1) {
            int p = parent_[u];
            if (res > 0) {
                flowv[p] += res;
            } else {
                ll dp = -res - 1;
                ll cand = pcap[u] < dp ? pcap[u] : dp;
                if (cand > best[p]) best[p] = cand;
            }
        }
    }
    printf("%lld\n", exits);
    return 0;
}
