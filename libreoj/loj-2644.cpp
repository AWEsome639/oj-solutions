#include <bits/stdc++.h>
using namespace std;

int ntype;
int stock[6];
int Y[6][3];

vector<int> sig;
vector<int> tgt(5, 0);
vector<array<int,3>> path;

int gateFunc(int t, int ma, int mb) {
    int res = 0;
    for (int r = 0; r < 16; r++) {
        int a = (ma >> r) & 1, b = (mb >> r) & 1;
        int o = (a == 0 && b == 0) ? Y[t][0] : (a == 1 && b == 1) ? Y[t][2] : Y[t][1];
        if (o) res |= (1 << r);
    }
    return res;
}

map<string, bool> failMemo;

string key(int depth, vector<int>& stk) {
    vector<int> s = sig;
    sort(s.begin(), s.end());
    string k;
    for (int x : s) { k += (char)(x & 255); k += (char)(x >> 8); }
    k += '|';
    for (int t = 1; t <= ntype; t++) k += (char)stk[t];
    k += '|'; k += (char)depth;
    return k;
}

bool hasTarget(int t) {
    for (int s : sig) if (s == t) return true;
    return false;
}

bool targetsMet() {
    for (int t = 1; t <= 4; t++) if (!hasTarget(tgt[t])) return false;
    return true;
}

int missingCount() {
    int m = 0;
    for (int t = 1; t <= 4; t++) if (!hasTarget(tgt[t])) m++;
    return m;
}

bool dfs(int depth, int limit, vector<int>& stk) {
    if (targetsMet()) return true;
    if (depth == limit) return false;
    string k = key(depth, stk);
    if (failMemo.count(k)) return false;
    if (missingCount() > limit - depth) { failMemo[k] = false; return false; }

    for (int t = 1; t <= ntype; t++) {
        if (stk[t] <= 0) continue;
        for (int i = 0; i < (int)sig.size(); i++) {
            for (int j = i + 1; j < (int)sig.size(); j++) {
                int m = gateFunc(t, sig[i], sig[j]);
                bool dup = find(sig.begin(), sig.end(), m) != sig.end();
                if (dup) continue;
                sig.push_back(m);
                stk[t]--;
                path.push_back({t, i, j});
                if (dfs(depth + 1, limit, stk)) return true;
                path.pop_back();
                stk[t]++;
                sig.pop_back();
            }
        }
    }
    failMemo[k] = false;
    return false;
}

int main() {
    scanf("%d", &ntype);
    int totalStock = 0;
    for (int t = 1; t <= ntype; t++) {
        scanf("%d %d %d %d", &stock[t], &Y[t][0], &Y[t][1], &Y[t][2]);
        totalStock += stock[t];
    }
    vector<int> inp(5, 0);
    for (int r = 0; r < 16; r++) {
        for (int j = 1; j <= 4; j++) { int x; scanf("%d", &x); if (x) inp[j] |= (1 << r); }
        for (int j = 1; j <= 4; j++) { int x; scanf("%d", &x); if (x) tgt[j] |= (1 << r); }
    }
    for (int j = 1; j <= 4; j++) sig.push_back(inp[j]);

    bool solved = false;
    for (int limit = 0; limit <= totalStock; limit++) {
        vector<int> stk(stock, stock + ntype + 1);
        path.clear();
        failMemo.clear();
        if (dfs(0, limit, stk)) { solved = true; break; }
    }

    if (!solved) { printf("No\n"); return 0; }
    printf("Yes\n");
    printf("%d\n", (int)path.size());
    for (int i = 0; i < (int)path.size(); i++) {
        int S = i + 5;
        printf("%d %d %d %d\n", S, path[i][0], path[i][2] + 1, path[i][1] + 1);
    }
    vector<int> outIds;
    for (int t = 1; t <= 4; t++) {
        for (int s = 0; s < (int)sig.size(); s++) if (sig[s] == tgt[t]) { outIds.push_back(s + 1); break; }
    }
    printf("%d %d %d %d\n", outIds[0], outIds[1], outIds[2], outIds[3]);
    return 0;
}
// Time: O(g^(2p)), Memory: O(p + memo states)
