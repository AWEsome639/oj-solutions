#include <bits/stdc++.h>
using namespace std;

typedef long long ll;
typedef __int128 lll;

struct Frac {
    lll num, den;
};

lll gcdlll(lll a, lll b) {
    while (b) { lll t = a % b; a = b; b = t; }
    return a < 0 ? -a : a;
}

Frac reduce(Frac f) {
    if (f.num == 0) { f.den = 1; return f; }
    lll g = gcdlll(f.num, f.den);
    f.num /= g; f.den /= g;
    return f;
}

Frac add(Frac a, Frac b) {
    Frac r;
    r.num = a.num * b.den + b.num * a.den;
    r.den = a.den * b.den;
    return reduce(r);
}

Frac divR(Frac a, ll r) {
    Frac r2;
    r2.num = a.num;
    r2.den = a.den * (lll)r;
    return reduce(r2);
}

void print128(lll x) {
    if (x == 0) { printf("0"); return; }
    string s;
    while (x) { s += char('0' + (int)(x % 10)); x /= 10; }
    reverse(s.begin(), s.end());
    printf("%s", s.c_str());
}

int main() {
    int n;
    scanf("%d", &n);
    vector<ll> r(n + 1);
    vector<vector<int>> g(n + 1);
    for (int i = 1; i <= n; i++) {
        scanf("%lld", &r[i]);
        for (int j = 0; j < r[i]; j++) {
            int x; scanf("%d", &x);
            g[i].push_back(x);
        }
    }

    if (r[1] == 0) {
        printf("1\n");
        return 0;
    }

    vector<Frac> w(n + 1);
    w[1] = {1, 1};
    for (int j = 2; j <= n; j++) {
        Frac sum = {0, 1};
        for (int i = 1; i < j; i++) {
            for (int t : g[i]) if (t == j) sum = add(sum, w[i]);
        }
        if (r[j] == 0) w[j] = {0, 1};
        else w[j] = divR(sum, r[j]);
    }

    lll D = 1;
    for (int i = 1; i <= n; i++) {
        if (w[i].num == 0) continue;
        lll g = gcdlll(D, w[i].den);
        D = D / g * w[i].den;
    }

    lll w1 = w[1].num * (D / w[1].den);
    lll ans = (lll)r[1] * w1;
    print128(ans);
    printf("\n");
    return 0;
}
// Time: O(n^2 + edges), Memory: O(n + edges)
