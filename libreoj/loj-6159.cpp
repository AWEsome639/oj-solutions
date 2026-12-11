#include <cstdio>
#include <vector>
#include <algorithm>
#include <queue>
#include <unordered_map>
using namespace std;

typedef unsigned long long ull;

static ull mulmod(ull a, ull b, ull m) { return (a * b) % m; }
static ull powmod(ull a, ull e, ull m) {
    ull r = 1 % m;
    while (e) {
        if (e & 1) r = mulmod(r, a, m);
        a = mulmod(a, a, m);
        e >>= 1;
    }
    return r;
}
static bool isPrime(ull n) {
    if (n < 2) return false;
    for (ull p = 2; p <= 7; ++p) {
        if (n % p == 0) return n == p;
    }
    ull d = n - 1;
    int s = 0;
    while (!(d & 1)) { d >>= 1; ++s; }
    static const ull base[4] = {2, 3, 5, 7};
    for (int i = 0; i < 4; ++i) {
        ull a = base[i];
        if (a % n == 0) continue;
        ull x = powmod(a, d, n);
        if (x == 1 || x == n - 1) continue;
        bool ok = false;
        for (int r = 1; r < s; ++r) {
            x = mulmod(x, x, n);
            if (x == n - 1) { ok = true; break; }
        }
        if (!ok) return false;
    }
    return true;
}
static ull gcdull(ull a, ull b) { while (b) { ull t = a % b; a = b; b = t; } return a; }

static ull pollard(ull n) {
    if (n % 2 == 0) return 2;
    if (n % 3 == 0) return 3;
    for (ull c = 1; ; ++c) {
        ull y = 2, x = 2, g = 1, q = 1, ys = 0;
        ull r = 1;
        while (g == 1) {
            x = y;
            for (ull i = 0; i < r; ++i) y = (mulmod(y, y, n) + c) % n;
            ull k = 0;
            while (k < r && g == 1) {
                ys = y;
                ull lim = r - k < 128 ? r - k : 128;
                for (ull i = 0; i < lim; ++i) {
                    y = (mulmod(y, y, n) + c) % n;
                    ull diff = x > y ? x - y : y - x;
                    q = mulmod(q, diff, n);
                }
                g = gcdull(q, n);
                k += 128;
            }
            r <<= 1;
        }
        if (g == n) {
            g = 1;
            while (g == 1) {
                ys = (mulmod(ys, ys, n) + c) % n;
                ull diff = x > ys ? x - ys : ys - x;
                g = gcdull(diff, n);
            }
        }
        if (g != n) return g;
    }
}

static void factor(ull n, vector<ull> &out) {
    if (n == 1) return;
    if (isPrime(n)) { out.push_back(n); return; }
    ull d = pollard(n);
    factor(d, out);
    factor(n / d, out);
}

int main() {
    int n;
    if (scanf("%d", &n) != 1) return 0;
    vector<pair<int, int> > edges(n - 1);
    for (int i = 0; i < n - 1; ++i) {
        int u, v;
        scanf("%d %d", &u, &v);
        edges[i] = make_pair(u, v);
    }
    vector<int> val(n + 1);
    bool any = false;
    for (int i = 1; i <= n; ++i) {
        scanf("%d", &val[i]);
        if (val[i] > 1) any = true;
    }
    unordered_map<int, vector<pair<int, int> > > groups;
    groups.reserve(edges.size() * 2 + 16);
    unordered_map<int, vector<int> > cache;
    cache.reserve(1024);
    for (int e = 0; e < (int)edges.size(); ++e) {
        int u = edges[e].first, v = edges[e].second;
        int g = (int)gcdull((ull)val[u], (ull)val[v]);
        if (g <= 1) continue;
        unordered_map<int, vector<int> >::iterator ci = cache.find(g);
        if (ci == cache.end()) {
            vector<ull> fs;
            factor((ull)g, fs);
            sort(fs.begin(), fs.end());
            fs.erase(unique(fs.begin(), fs.end()), fs.end());
            vector<int> pf;
            for (size_t j = 0; j < fs.size(); ++j) pf.push_back((int)fs[j]);
            ci = cache.insert(make_pair(g, pf)).first;
        }
        const vector<int> &pf = ci->second;
        for (size_t j = 0; j < pf.size(); ++j) groups[pf[j]].push_back(edges[e]);
    }
    int ans = any ? 1 : 0;
    vector<int> head(n + 1, -1), seen(n + 1, 0), dist(n + 1, 0);
    vector<int> to, nxt;
    to.reserve(edges.size() * 2);
    nxt.reserve(edges.size() * 2);
    vector<int> touched;
    int token = 0;
    queue<int> q;
    for (unordered_map<int, vector<pair<int, int> > >::iterator it = groups.begin(); it != groups.end(); ++it) {
        vector<pair<int, int> > &es = it->second;
        to.clear(); nxt.clear(); touched.clear();
        for (size_t k = 0; k < es.size(); ++k) {
            int u = es[k].first, v = es[k].second;
            if (head[u] == -1) touched.push_back(u);
            if (head[v] == -1) touched.push_back(v);
            to.push_back(v); nxt.push_back(head[u]); head[u] = (int)to.size() - 1;
            to.push_back(u); nxt.push_back(head[v]); head[v] = (int)to.size() - 1;
        }
        ++token;
        for (size_t k = 0; k < touched.size(); ++k) {
            int start = touched[k];
            if (seen[start] == token) continue;
            int far = start, farD = 0;
            seen[start] = token; dist[start] = 0;
            q.push(start);
            while (!q.empty()) {
                int u = q.front(); q.pop();
                if (dist[u] > farD) { farD = dist[u]; far = u; }
                for (int e2 = head[u]; e2 != -1; e2 = nxt[e2]) {
                    int v = to[e2];
                    if (seen[v] == token) continue;
                    seen[v] = token;
                    dist[v] = dist[u] + 1;
                    q.push(v);
                }
            }
            ++token;
            int diam = 0;
            seen[far] = token; dist[far] = 0;
            q.push(far);
            while (!q.empty()) {
                int u = q.front(); q.pop();
                if (dist[u] > diam) diam = dist[u];
                for (int e2 = head[u]; e2 != -1; e2 = nxt[e2]) {
                    int v = to[e2];
                    if (seen[v] == token) continue;
                    seen[v] = token;
                    dist[v] = dist[u] + 1;
                    q.push(v);
                }
            }
            if (diam + 1 > ans) ans = diam + 1;
        }
        for (size_t k = 0; k < touched.size(); ++k) head[touched[k]] = -1;
        ++token;
    }
    printf("%d\n", ans);
    return 0;
}
