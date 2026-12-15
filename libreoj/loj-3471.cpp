#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
const ll INF = (ll)4e18;

struct Arc {
    int u, to, c;
    ll p;
    int orig;
};

int main() {
    int N, M;
    if (scanf("%d%d", &N, &M) != 2) return 0;
    vector<Arc> arr(2 * M);
    for (int i = 0; i < M; i++) {
        int a, b, c;
        ll p;
        scanf("%d%d%d%lld", &a, &b, &c, &p);
        arr[2 * i].u = a; arr[2 * i].to = b; arr[2 * i].c = c; arr[2 * i].p = p; arr[2 * i].orig = 2 * i;
        arr[2 * i + 1].u = b; arr[2 * i + 1].to = a; arr[2 * i + 1].c = c; arr[2 * i + 1].p = p; arr[2 * i + 1].orig = 2 * i + 1;
    }
    sort(arr.begin(), arr.end(), [](const Arc &x, const Arc &y) {
        if (x.u != y.u) return x.u < y.u;
        return x.c < y.c;
    });
    int A2 = 2 * M;
    vector<int> groupOfOrig(A2), nodeStart(N + 2, A2), nodeEnd(N + 2, A2);
    vector<int> groupStart, groupEnd, groupNode;
    vector<ll> groupSum;
    vector<int> arcGroup(A2), arcRevGroup(A2);
    int G = 0;
    for (int i = 0; i < A2; ) {
        int j = i + 1;
        while (j < A2 && arr[j].u == arr[i].u && arr[j].c == arr[i].c) j++;
        int g = G++;
        ll s = 0;
        for (int k = i; k < j; k++) {
            groupOfOrig[arr[k].orig] = g;
            s += arr[k].p;
        }
        groupStart.push_back(i);
        groupEnd.push_back(j);
        groupNode.push_back(arr[i].u);
        groupSum.push_back(s);
        i = j;
    }
    for (int i = 0; i < A2; i++) {
        if (i == 0 || arr[i].u != arr[i - 1].u) nodeStart[arr[i].u] = i;
        if (i == A2 - 1 || arr[i + 1].u != arr[i].u) nodeEnd[arr[i].u] = i + 1;
        arcGroup[i] = groupOfOrig[arr[i].orig];
        arcRevGroup[i] = groupOfOrig[arr[i].orig ^ 1];
    }
    int totalStates = (N + 1) + G;
    vector<ll> dist(totalStates, INF);
    typedef pair<ll, int> PII;
    priority_queue<PII, vector<PII>, greater<PII> > pq;
    dist[1] = 0;
    pq.push(make_pair(0LL, 1));
    while (!pq.empty()) {
        PII top = pq.top(); pq.pop();
        ll d = top.first; int st = top.second;
        if (d != dist[st]) continue;
        if (st <= N) {
            int u = st;
            for (int k = nodeStart[u]; k < nodeEnd[u]; k++) {
                int gu = arcGroup[k];
                int gv = arcRevGroup[k];
                int v = arr[k].to;
                ll p = arr[k].p;
                ll c1 = d + groupSum[gu] - p;
                if (c1 < dist[v]) { dist[v] = c1; pq.push(make_pair(c1, v)); }
                ll c2 = d + p;
                if (c2 < dist[v]) { dist[v] = c2; pq.push(make_pair(c2, v)); }
                int gs = N + 1 + gv;
                if (d < dist[gs]) { dist[gs] = d; pq.push(make_pair(d, gs)); }
            }
        } else {
            int g = st - (N + 1);
            ll sg = groupSum[g];
            for (int k = groupStart[g]; k < groupEnd[g]; k++) {
                int v = arr[k].to;
                ll nd = d + sg - arr[k].p;
                if (nd < dist[v]) { dist[v] = nd; pq.push(make_pair(nd, v)); }
            }
        }
    }
    if (dist[N] >= INF / 2) printf("-1\n");
    else printf("%lld\n", dist[N]);
    return 0;
}
