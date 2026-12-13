#include <bits/stdc++.h>
using namespace std;

static int cid(char c) {
    if (c == 'A') return 0;
    if (c == 'G') return 1;
    if (c == 'U') return 2;
    return 3;
}

struct Trie {
    vector<array<int, 4>> ch;
    vector<vector<int>> term;
    Trie() {
        ch.push_back({-1, -1, -1, -1});
        term.push_back({});
    }
    int newNode() {
        ch.push_back({-1, -1, -1, -1});
        term.push_back({});
        return (int)ch.size() - 1;
    }
    int insert(const string &s, int idx) {
        int u = 0;
        for (char c : s) {
            int x = cid(c);
            if (ch[u][x] == -1) {
                int v = newNode();
                ch[u][x] = v;
            }
            u = ch[u][x];
        }
        term[u].push_back(idx);
        return u;
    }
    int walk(const string &s) {
        int u = 0;
        for (char c : s) {
            int x = cid(c);
            if (ch[u][x] == -1) return -1;
            u = ch[u][x];
        }
        return u;
    }
};

vector<int> tinU, toutU, tinV, toutV;
int timerU, timerV;

void dfsU(const Trie &tr, int u) {
    tinU[u] = ++timerU;
    for (int x = 0; x < 4; x++)
        if (tr.ch[u][x] != -1) dfsU(tr, tr.ch[u][x]);
    toutU[u] = timerU;
}
void dfsV(const Trie &tr, int u) {
    tinV[u] = ++timerV;
    for (int x = 0; x < 4; x++)
        if (tr.ch[u][x] != -1) dfsV(tr, tr.ch[u][x]);
    toutV[u] = timerV;
}

struct BIT {
    int n;
    vector<int> t;
    BIT(int n) : n(n), t(n + 2, 0) {}
    void add(int i, int v) { for (; i <= n; i += i & -i) t[i] += v; }
    int sum(int i) { int s = 0; for (; i > 0; i -= i & -i) s += t[i]; return s; }
    int range(int l, int r) { return sum(r) - sum(l - 1); }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N, M;
    cin >> N >> M;
    vector<string> s(N + 1);
    Trie pre, suf;
    vector<int> termU(N + 1), termV(N + 1);
    for (int i = 1; i <= N; i++) {
        cin >> s[i];
        termU[i] = pre.insert(s[i], i);
        string r = s[i];
        reverse(r.begin(), r.end());
        termV[i] = suf.insert(r, i);
    }

    int U = (int)pre.ch.size(), V = (int)suf.ch.size();
    tinU.assign(U, 0); toutU.assign(U, 0);
    tinV.assign(V, 0); toutV.assign(V, 0);
    timerU = timerV = 0;
    dfsU(pre, 0);
    dfsV(suf, 0);

    vector<int> qL2(M), qR2(M), qAns(M, 0);
    vector<vector<pair<int, int>>> evAt(U + 1); // at prefix x: (delta query, event)
    // Build queries
    for (int q = 0; q < M; q++) {
        string P, Q;
        cin >> P >> Q;
        int pu = pre.walk(P);
        string rq = Q;
        reverse(rq.begin(), rq.end());
        int qu = suf.walk(rq);
        if (pu == -1 || qu == -1) {
            qAns[q] = 0;
            continue;
        }
        qL2[q] = tinV[qu];
        qR2[q] = toutV[qu];
        int L1 = tinU[pu], R1 = toutU[pu];
        evAt[R1].push_back({q, 1});
        if (L1 > 1) evAt[L1 - 1].push_back({q, -1});
    }

    vector<pair<int, int>> points; // (tinU, tinV)
    for (int i = 1; i <= N; i++)
        points.push_back({tinU[termU[i]], tinV[termV[i]]});
    sort(points.begin(), points.end());

    BIT bit(V);
    int ptr = 0;
    // sweep x from 1..U
    for (int x = 1; x <= U; x++) {
        while (ptr < (int)points.size() && points[ptr].first <= x) {
            bit.add(points[ptr].second, 1);
            ptr++;
        }
        for (auto &e : evAt[x]) {
            int q = e.first, sign = e.second;
            qAns[q] += sign * bit.range(qL2[q], qR2[q]);
        }
    }

    for (int q = 0; q < M; q++) cout << qAns[q] << '\n';
    return 0;
}
// Time: O(total length + (N+M) log nodes), Memory: O(total length)
