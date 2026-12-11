#include <iostream>
using namespace std;

typedef long long i64;
const i64 MOD = 1000000007LL;

struct Sq {
    i64 v[2][2];
};

Sq operator*(const Sq &x, const Sq &y) {
    Sq z;
    for (int i = 0; i < 2; ++i)
        for (int j = 0; j < 2; ++j)
            z.v[i][j] = (x.v[i][0] * y.v[0][j] + x.v[i][1] * y.v[1][j]) % MOD;
    return z;
}

Sq power(Sq base, i64 e) {
    Sq r;
    r.v[0][0] = r.v[1][1] = 1;
    r.v[0][1] = r.v[1][0] = 0;
    while (e > 0) {
        if (e & 1) r = r * base;
        base = base * base;
        e >>= 1;
    }
    return r;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);
    i64 n;
    if (!(cin >> n)) return 0;
    Sq m;
    m.v[0][0] = 1; m.v[0][1] = 1;
    m.v[1][0] = 1; m.v[1][1] = 0;
    Sq p = power(m, n);
    i64 fn = p.v[0][1];
    i64 fn1 = p.v[0][0];
    cout << fn * fn1 % MOD << "\n";
    return 0;
}
