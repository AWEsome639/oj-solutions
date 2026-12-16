#include <bits/stdc++.h>
using namespace std;

struct VecHash {
    size_t operator()(const vector<int>& v) const {
        unsigned long long h = 1469598103934665603ULL;
        for (size_t i = 0; i < v.size(); i++) {
            h ^= (unsigned long long)(v[i] + 0x9e3779b9U);
            h *= 1099511628211ULL;
            h ^= h >> 29;
        }
        h ^= (unsigned long long)v.size() * 0x9e3779b97f4a7c15ULL;
        return (size_t)h;
    }
};

static unordered_map<vector<int>, int, VecHash> canonMap;
static int nextCls = 1;
static int K;
static vector<vector<int>> chG, chH;
static vector<int> szG, szH, clsG, clsH;

static int getCls(const vector<int>& key) {
    unordered_map<vector<int>, int, VecHash>::iterator it = canonMap.find(key);
    if (it != canonMap.end()) return it->second;
    int id = nextCls++;
    canonMap.insert(make_pair(key, id));
    return id;
}

static void buildTree(int n, const vector<int>& par, int root,
                      vector<vector<int>>& ch, vector<int>& sz, vector<int>& cls) {
    ch.assign(n + 1, vector<int>());
    for (int i = 1; i <= n; i++) {
        if (par[i] != -1) ch[par[i]].push_back(i);
    }
    vector<int> order;
    order.reserve(n);
    vector<int> st;
    st.push_back(root);
    while (!st.empty()) {
        int u = st.back();
        st.pop_back();
        order.push_back(u);
        for (size_t i = 0; i < ch[u].size(); i++) st.push_back(ch[u][i]);
    }
    sz.assign(n + 1, 1);
    cls.assign(n + 1, 0);
    vector<int> key;
    for (int idx = n - 1; idx >= 0; idx--) {
        int u = order[idx];
        key.clear();
        int s = 1;
        for (size_t i = 0; i < ch[u].size(); i++) {
            int v = ch[u][i];
            s += sz[v];
            key.push_back(cls[v]);
        }
        sz[u] = s;
        sort(key.begin(), key.end());
        cls[u] = getCls(key);
    }
    for (int u = 1; u <= n; u++) {
        if (ch[u].size() > 1) {
            const vector<int>& cl = cls;
            sort(ch[u].begin(), ch[u].end(), [&cl](int a, int b) { return cl[a] < cl[b]; });
        }
    }
}

static bool solvePair(int u, int v);

static bool chooseMatch(const vector<int>& lg, const vector<int>& lh,
                        int idx, int usedMask) {
    if (idx == (int)lh.size()) return true;
    int h = lh[idx];
    for (int i = 0; i < (int)lg.size(); i++) {
        if (usedMask & (1 << i)) continue;
        int g = lg[i];
        if (szG[g] < szH[h]) continue;
        if (szG[g] == szH[h]) continue; /* same size, different class: cannot be isomorphic after deleting */
        if (solvePair(g, h)) {
            if (chooseMatch(lg, lh, idx + 1, usedMask | (1 << i))) return true;
        }
    }
    return false;
}

static bool solvePair(int u, int v) {
    vector<int> lg, lh;
    while (true) {
        if (clsG[u] == clsH[v]) return true;
        int d = szG[u] - szH[v];
        if (d <= 0) return false;
        if (d > K) return false;
        const vector<int>& ag = chG[u];
        const vector<int>& ah = chH[v];
        if (ah.empty()) return true; /* H leaf: delete all descendants of u */
        if (ag.empty()) return false;
        lg.clear();
        lh.clear();
        size_t i = 0, j = 0;
        bool overflow = false;
        while (i < ag.size() || j < ah.size()) {
            if (i < ag.size() && j < ah.size() && clsG[ag[i]] == clsH[ah[j]]) {
                i++;
                j++;
            } else if (j == ah.size() || (i < ag.size() && clsG[ag[i]] < clsH[ah[j]])) {
                lg.push_back(ag[i]);
                i++;
                if ((int)lg.size() > d) { overflow = true; break; }
            } else {
                lh.push_back(ah[j]);
                j++;
                if ((int)lh.size() > d) { overflow = true; break; }
            }
        }
        if (overflow) return false;
        if (lh.empty()) return true;
        if (lg.empty()) return false;
        if (lh.size() > lg.size()) return false;
        if (lh.size() == 1 && lg.size() == 1) {
            int g = lg[0], h = lh[0];
            if (szG[g] <= szH[h]) return false;
            u = g;
            v = h;
            continue;
        }
        return chooseMatch(lg, lh, 0, 0);
    }
}

int main() {
    freopen("iso.in", "r", stdin);
    freopen("iso.out", "w", stdout);
    int C, T;
    if (scanf("%d %d %d", &C, &T, &K) != 3) return 0;
    canonMap.reserve(1 << 20);
    canonMap.max_load_factor(0.7f);
    while (T--) {
        int n1;
        scanf("%d", &n1);
        vector<int> p1(n1 + 1);
        int root1 = -1;
        for (int i = 1; i <= n1; i++) {
            scanf("%d", &p1[i]);
            if (p1[i] == -1) root1 = i;
        }
        int n2;
        scanf("%d", &n2);
        vector<int> p2(n2 + 1);
        int root2 = -1;
        for (int i = 1; i <= n2; i++) {
            scanf("%d", &p2[i]);
            if (p2[i] == -1) root2 = i;
        }
        /* Build H first then G? buildTree sorts using clsG for both, so fix below */
        buildTree(n1, p1, root1, chG, szG, clsG);
        buildTree(n2, p2, root2, chH, szH, clsH);
        printf("%s\n", solvePair(root1, root2) ? "Yes" : "No");
    }
    return 0;
}
