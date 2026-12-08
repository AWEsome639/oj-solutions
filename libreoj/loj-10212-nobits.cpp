#include <cstdio>
#include <cstring>
#include <cmath>
#include <vector>
#include <algorithm>
#include <iostream>
using namespace std;

using i128 = __int128_t;

static i128 egcd(i128 a, i128 b, i128 &x, i128 &y) {
    if (b == 0) { x = 1; y = 0; return a; }
    i128 x1, y1;
    i128 g = egcd(b, a % b, x1, y1);
    x = y1;
    y = x1 - (a / b) * y1;
    return g;
}

static void print128(i128 v) {
    if (v == 0) { cout << '0'; return; }
    string s;
    while (v > 0) { s.push_back(char('0' + (int)(v % 10))); v /= 10; }
    reverse(s.begin(), s.end());
    cout << s;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n;
    if (!(cin >> n)) return 0;
    i128 x = 0, mod = 1;
    for (int i = 0; i < n; ++i) {
        long long a, b;
        cin >> a >> b;
        b %= a;  // 余数语义
        if (a == 1) continue;
        long long need = (long long)(((b - x % a) % a + a) % a);
        long long cur = (long long)(mod % a);
        i128 p, q;
        i128 g = egcd(cur, a, p, q);
        // g == 1（题目保证 a_i 两两互质）
        p = ((p % a) + a) % a;
        i128 t = (i128)need * p % a;
        x += mod * t;
        mod *= a;
        x %= mod;
    }
    if (x == 0) x = mod;  // 最小正整数解
    print128(x);
    cout << '\n';
    return 0;
}
