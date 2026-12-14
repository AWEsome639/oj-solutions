#include <bits/stdc++.h>
using namespace std;

const int MAXV = 1000000;
int spf[MAXV + 1];

void sieve() {
    for (int i = 1; i <= MAXV; i++) spf[i] = i;
    for (int i = 2; i * i <= MAXV; i++) {
        if (spf[i] == i) {
            for (int j = i * i; j <= MAXV; j += i) {
                if (spf[j] == j) spf[j] = i;
            }
        }
    }
}

int omega(int x) {
    int c = 0;
    while (x > 1) {
        x /= spf[x];
        c++;
    }
    return c;
}

vector<pair<int, int>> factor(int x) {
    vector<pair<int, int>> f;
    while (x > 1) {
        int p = spf[x], e = 0;
        while (x % p == 0) { x /= p; e++; }
        f.push_back({p, e});
    }
    return f;
}

void genDiv(const vector<pair<int, int>>& f, int pos, int cur, vector<int>& out) {
    if (pos == (int)f.size()) { out.push_back(cur); return; }
    int p = f[pos].first, e = f[pos].second;
    int mul = 1;
    for (int i = 0; i <= e; i++) {
        genDiv(f, pos + 1, cur * mul, out);
        mul *= p;
    }
}

int gcdInt(int a, int b) { return b ? gcdInt(b, a % b) : a; }

int best1O[MAXV + 1], best1I[MAXV + 1];
int best2O[MAXV + 1], best2I[MAXV + 1];

void insertCand(int d, int o, int idx) {
    if (best1I[d] == 0) { best1O[d] = o; best1I[d] = idx; return; }
    if (o < best1O[d] || (o == best1O[d] && idx < best1I[d])) {
        best2O[d] = best1O[d]; best2I[d] = best1I[d];
        best1O[d] = o; best1I[d] = idx;
    } else if (best2I[d] == 0 || o < best2O[d] || (o == best2O[d] && idx < best2I[d])) {
        best2O[d] = o; best2I[d] = idx;
    }
}

int main() {
    sieve();
    int n;
    scanf("%d", &n);
    vector<int> a(n + 1), om(n + 1);
    vector<vector<int>> divs(n + 1);
    for (int i = 1; i <= n; i++) {
        scanf("%d", &a[i]);
        om[i] = omega(a[i]);
        vector<pair<int, int>> f = factor(a[i]);
        genDiv(f, 0, 1, divs[i]);
        for (int d : divs[i]) insertCand(d, om[i], i);
    }
    for (int i = 1; i <= n; i++) {
        int bd = INT_MAX, bi = -1;
        for (int d : divs[i]) {
            for (int t = 0; t < 2; t++) {
                int j = (t == 0 ? best1I[d] : best2I[d]);
                if (j == 0 || j == i) continue;
                int g = gcdInt(a[i], a[j]);
                int og = omega(g);
                int dist = om[i] + om[j] - 2 * og;
                if (dist < bd || (dist == bd && j < bi)) { bd = dist; bi = j; }
            }
        }
        printf("%d\n", bi);
    }
    return 0;
}
// Time: O(n * d(a_i) * log MAXV), Memory: O(MAXV + n * d(a_i))
