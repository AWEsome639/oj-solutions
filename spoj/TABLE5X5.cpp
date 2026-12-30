#include <cstdio>
#include <cstring>
#include <unordered_map>
#include <vector>
using namespace std;
typedef long long ll;

int chosenStep[25];

ll countWays() {
    // DP over steps: map mask -> ways
    static unordered_map<int, ll> cur, nxt;
    cur.clear();
    cur.reserve(256);
    cur[0] = 1;
    for (int t = 1; t <= 25; t++) {
        nxt.clear();
        nxt.reserve(256);
        for (auto &kv : cur) {
            int mask = kv.first;
            ll w = kv.second;
            for (int c = 0; c < 25; c++) {
                if (mask >> c & 1) continue;
                int i = c / 5, j = c % 5;
                if (i > 0 && !((mask >> (c - 5)) & 1)) continue;
                if (j > 0 && !((mask >> (c - 1)) & 1)) continue;
                if (chosenStep[c] != -1 && chosenStep[c] != t) continue;
                nxt[mask | (1 << c)] += w;
            }
        }
        cur.swap(nxt);
    }
    ll res = 0;
    for (auto &kv : cur) res += kv.second;
    return res;
}

int main() {
    ll order;
    char desc[64];
    if (scanf("%lld", &order) != 1) return 0;
    if (scanf("%s", desc) != 1) return 0;
    int n = (int)strlen(desc);

    // unrank
    for (int c = 0; c < 25; c++) chosenStep[c] = -1;
    char out[32];
    ll r = order;
    for (int c = 0; c < 25; c++) {
        int i = c / 5, j = c % 5;
        int lo = 1;
        if (i > 0) lo = max(lo, (out[c - 5] - 'A' + 1) + 1);
        if (j > 0) lo = max(lo, (out[c - 1] - 'A' + 1) + 1);
        int pick = -1;
        for (int v = lo; v <= 25; v++) {
            bool used = false;
            for (int p = 0; p < c; p++) if (out[p] - 'A' + 1 == v) { used = true; break; }
            if (used) continue;
            chosenStep[c] = v;
            ll cnt = countWays();
            if (r > cnt) { r -= cnt; chosenStep[c] = -1; }
            else { pick = v; break; }
        }
        if (pick < 0) {
            for (int v = lo; v <= 25; v++) {
                bool used = false;
                for (int p = 0; p < c; p++) if (out[p] - 'A' + 1 == v) { used = true; break; }
                if (!used) { pick = v; break; }
            }
        }
        chosenStep[c] = pick;
        out[c] = (char)('A' + pick - 1);
    }
    out[25] = 0;
    printf("%s\n", out);

    // rank of desc
    for (int c = 0; c < 25; c++) chosenStep[c] = -1;
    ll rank = 1;
    for (int c = 0; c < 25 && c < n; c++) {
        int actual = desc[c] - 'A' + 1;
        int i = c / 5, j = c % 5;
        int lo = 1;
        if (i > 0) lo = max(lo, (desc[c - 5] - 'A' + 1) + 1);
        if (j > 0) lo = max(lo, (desc[c - 1] - 'A' + 1) + 1);
        for (int v = lo; v < actual; v++) {
            bool used = false;
            for (int p = 0; p < c; p++) if (desc[p] - 'A' + 1 == v) { used = true; break; }
            if (used) continue;
            chosenStep[c] = v;
            rank += countWays();
        }
        chosenStep[c] = actual;
    }
    printf("%lld\n", rank);
    return 0;
}
