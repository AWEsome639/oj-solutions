#include <bits/stdc++.h>
using namespace std;
static const int BUFSIZE = 1 << 20;
static char buf[BUFSIZE];
static int bufPos = 0, bufLen = 0;
static inline char readChar() {
    if (bufPos >= bufLen) {
        bufLen = (int)fread(buf, 1, BUFSIZE, stdin);
        bufPos = 0;
        if (bufLen <= 0) return 0;
    }
    return buf[bufPos++];
}
static inline int readInt() {
    char c;
    do { c = readChar(); } while (c <= ' ' && c);
    int x = 0;
    while (c >= '0' && c <= '9') { x = x * 10 + (c - '0'); c = readChar(); }
    return x;
}
typedef long long ll;
static const ll INF = (ll)4e18;
static ll dijkstra(int P, const vector<int>& head, const vector<int>& to,
                   const vector<int>& wt, const vector<int>& nxt) {
    vector<ll> dist(P + 1, INF);
    priority_queue<pair<ll,int>, vector<pair<ll,int>>, greater<pair<ll,int>>> pq;
    dist[1] = 0;
    pq.push({0, 1});
    while (!pq.empty()) {
        ll d = pq.top().first; int u = pq.top().second; pq.pop();
        if (d != dist[u]) continue;
        for (int e = head[u]; e != -1; e = nxt[e]) {
            int v = to[e];
            ll nd = d + wt[e];
            if (nd < dist[v]) {
                dist[v] = nd;
                pq.push({nd, v});
            }
        }
    }
    ll sum = 0;
    for (int i = 1; i <= P; i++) sum += dist[i];
    return sum;
}
int main() {
    int N = readInt();
    while (N--) {
        int P = readInt(), Q = readInt();
        vector<int> headF(P + 1, -1), headR(P + 1, -1);
        vector<int> toF(Q), wtF(Q), nxtF(Q), toR(Q), wtR(Q), nxtR(Q);
        for (int e = 0; e < Q; e++) {
            int u = readInt(), v = readInt(), w = readInt();
            toF[e] = v; wtF[e] = w; nxtF[e] = headF[u]; headF[u] = e;
            toR[e] = u; wtR[e] = w; nxtR[e] = headR[v]; headR[v] = e;
        }
        ll ans = dijkstra(P, headF, toF, wtF, nxtF)
               + dijkstra(P, headR, toR, wtR, nxtR);
        printf("%lld\n", ans);
    }
    return 0;
}
